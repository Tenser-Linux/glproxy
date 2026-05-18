

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/dma-heap.h>
#include <stdint.h>


int glp_set_output_dmabuf(int fd, uint32_t width, uint32_t height,
                          uint32_t stride, uint32_t fourcc);

#define DRM_FORMAT_ABGR8888 0x34324241

int main(void)
{

    EGLDisplay dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (dpy == EGL_NO_DISPLAY) { fputs("eglGetDisplay\n", stderr); return 1; }
    EGLint maj = 0, min = 0;
    if (!eglInitialize(dpy, &maj, &min)) { fputs("eglInitialize\n", stderr); return 1; }
    printf("EGL %d.%d vendor=%s\n", maj, min, eglQueryString(dpy, EGL_VENDOR));

    EGLConfig cfg;
    EGLint nc = 0;
    EGLint cfg_attrs[] = {
        EGL_RENDERABLE_TYPE, 0x40,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_NONE
    };
    eglChooseConfig(dpy, cfg_attrs, &cfg, 1, &nc);
    printf("chose %d config(s)\n", nc);

    EGLint ctx_attrs[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
    EGLContext ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ctx_attrs);
    EGLSurface surf = eglCreatePbufferSurface(dpy, cfg, NULL);
    eglMakeCurrent(dpy, surf, surf, ctx);
    printf("made current; GL_RENDERER=%s\n", glGetString(GL_RENDERER));


    uint32_t W = 64, H = 64;
    uint32_t stride = W * 4;
    uint64_t size = (uint64_t)stride * H;

    int hp = open("/dev/dma_heap/system", O_RDWR);
    struct dma_heap_allocation_data ad = { .len = size, .fd_flags = O_RDWR | O_CLOEXEC };
    if (ioctl(hp, DMA_HEAP_IOCTL_ALLOC, &ad) < 0) { perror("DMA_ALLOC"); return 1; }
    int dmafd = ad.fd; close(hp);

    int rc = glp_set_output_dmabuf(dmafd, W, H, stride, DRM_FORMAT_ABGR8888);
    printf("glp_set_output_dmabuf rc=%d\n", rc);


    glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    eglSwapBuffers(dpy, surf);


    void *m = mmap(NULL, size, PROT_READ, MAP_SHARED, dmafd, 0);
    if (m == MAP_FAILED) { perror("mmap"); return 1; }
    uint8_t *px = m;
    printf("pixel[0,0] = %02x %02x %02x %02x  "
           "(ABGR8888 layout R G B A → 00 00 ff ff = blue)\n",
           px[0], px[1], px[2], px[3]);
    munmap(m, size);

    eglDestroySurface(dpy, surf);
    eglDestroyContext(dpy, ctx);
    eglTerminate(dpy);
    return 0;
}
