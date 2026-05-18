

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdint.h>
#include <linux/dma-heap.h>

int glp_set_output_dmabuf(int fd, uint32_t w, uint32_t h, uint32_t st, uint32_t fc);
int glp_present(void);

#define DRM_FORMAT_ABGR8888 0x34324241

static const char *VS =
    "#version 300 es\n"
    "in vec2 pos;\n"
    "void main(){ gl_Position = vec4(pos, 0.0, 1.0); }\n";
static const char *FS =
    "#version 300 es\n"
    "precision mediump float;\n"
    "uniform vec4 uColor;\n"
    "out vec4 frag;\n"
    "void main(){ frag = uColor; }\n";

static GLuint compile(GLenum t, const char *s)
{
    GLuint sh = glCreateShader(t);
    GLint len = strlen(s);
    glShaderSource(sh, 1, &s, &len);
    glCompileShader(sh);
    GLint ok = 0; glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) { fprintf(stderr, "shader compile fail\n"); exit(1); }
    return sh;
}

int main(void)
{
    EGLDisplay dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    eglInitialize(dpy, NULL, NULL);
    EGLConfig cfg; EGLint nc;
    eglChooseConfig(dpy, NULL, &cfg, 1, &nc);
    EGLint ctx_attrs[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
    EGLContext ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ctx_attrs);
    EGLSurface s = eglCreatePbufferSurface(dpy, cfg, NULL);
    eglMakeCurrent(dpy, s, s, ctx);


    void (*p_glClear)(GLbitfield) = (void *)eglGetProcAddress("glClear");
    fprintf(stderr, "eglGetProcAddress(\"glClear\") = %p\n", p_glClear);


    uint32_t W = 32, H = 32, stride = W * 4;
    uint64_t size = (uint64_t)stride * H;
    int hp = open("/dev/dma_heap/system", O_RDWR);
    struct dma_heap_allocation_data ad = { .len = size, .fd_flags = O_RDWR | O_CLOEXEC };
    if (ioctl(hp, DMA_HEAP_IOCTL_ALLOC, &ad) < 0) { perror("alloc"); return 1; }
    int dmafd = ad.fd; close(hp);
    glp_set_output_dmabuf(dmafd, W, H, stride, DRM_FORMAT_ABGR8888);
    glViewport(0, 0, W, H);


    GLuint vs = compile(GL_VERTEX_SHADER, VS);
    GLuint fs = compile(GL_FRAGMENT_SHADER, FS);
    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs); glAttachShader(prog, fs);
    glLinkProgram(prog);
    glUseProgram(prog);


    float quad[] = { -1, -1,  1, -1,  -1, 1,  1, 1 };
    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
    GLint pos = glGetAttribLocation(prog, "pos");
    glVertexAttribPointer(pos, 2, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(pos);


    GLint uColor = glGetUniformLocation(prog, "uColor");
    GLfloat color[4] = { 0.0f, 0.4f, 0.0f, 1.0f };
    glUniform4fv(uColor, 1, color);

    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glp_present();


    uint8_t px[4] = { 0xAA, 0xAA, 0xAA, 0xAA };
    glReadPixels(W / 2, H / 2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
    printf("glReadPixels mid-pixel = %02x %02x %02x %02x  "
           "(uniform vec4 was 0,0.4,0,1 → expect 00 66 00 ff)\n",
           px[0], px[1], px[2], px[3]);

    eglDestroyContext(dpy, ctx);
    eglTerminate(dpy);
    return 0;
}
