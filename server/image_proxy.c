

#include "server.h"
#include "gl_funcs.h"
#include "glproxy_proto.h"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2ext.h>
#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static EGLDisplay  (*p_eglGetCurrentDisplay)(void);
static EGLImageKHR (*p_eglCreateImageKHR)(EGLDisplay, EGLContext, EGLenum,
                                          EGLClientBuffer, const EGLint *);
static EGLBoolean  (*p_eglDestroyImageKHR)(EGLDisplay, EGLImageKHR);
static void (*p_glEGLImageTargetTexture2DOES)(GLenum, GLeglImageOES);
static void (*p_glEGLImageTargetRenderbufferStorageOES)(GLenum, GLeglImageOES);
static int  loaded;

static int load_funcs(void)
{
    if (loaded) return 0;
    void *m = dlopen("/vendor/lib64/egl/libGLES_mali.so", RTLD_NOW | RTLD_NOLOAD);
    if (!m) m = dlopen("/vendor/lib64/egl/libGLES_mali.so", RTLD_NOW | RTLD_GLOBAL);
    if (!m) {
        fprintf(stderr, "glproxy-srv: image: dlopen mali: %s\n", dlerror());
        return -1;
    }
#define LOAD(name) p_##name = dlsym(m, #name); \
    if (!p_##name) { fprintf(stderr, "glproxy-srv: image: missing %s\n", #name); return -1; }
    LOAD(eglGetCurrentDisplay);
    LOAD(eglCreateImageKHR);
    LOAD(eglDestroyImageKHR);
    LOAD(glEGLImageTargetTexture2DOES);
    LOAD(glEGLImageTargetRenderbufferStorageOES);
#undef LOAD
    loaded = 1;
    return 0;
}

#define SLOTS 1024
static EGLImageKHR g_images[SLOTS];
static pthread_mutex_t g_images_lock = PTHREAD_MUTEX_INITIALIZER;

static uint64_t slot_alloc(EGLImageKHR img)
{
    pthread_mutex_lock(&g_images_lock);
    uint64_t out = 0;
    for (int i = 0; i < SLOTS; i++) {
        if (g_images[i] == EGL_NO_IMAGE_KHR) {
            g_images[i] = img;
            out = (uint64_t)(i + 1);
            break;
        }
    }
    pthread_mutex_unlock(&g_images_lock);
    return out;
}

static EGLImageKHR slot_get(uint64_t handle)
{
    if (handle == 0 || handle > SLOTS) return EGL_NO_IMAGE_KHR;
    pthread_mutex_lock(&g_images_lock);
    EGLImageKHR img = g_images[handle - 1];
    pthread_mutex_unlock(&g_images_lock);
    return img;
}

static void slot_free(uint64_t handle)
{
    if (handle == 0 || handle > SLOTS) return;
    pthread_mutex_lock(&g_images_lock);
    g_images[handle - 1] = EGL_NO_IMAGE_KHR;
    pthread_mutex_unlock(&g_images_lock);
}

void glp_image_create_dmabuf(const struct glp_create_image_dmabuf_args *a,
                             int fd_in, struct glp_create_image_reply *out)
{
    out->status = -1;
    out->pad = 0;
    out->handle = 0;
    if (load_funcs()) return;
    if (fd_in < 0) {
        fprintf(stderr, "glproxy-srv: image: missing dmabuf fd\n");
        return;
    }
    if (a->num_planes < 1 || a->num_planes > GLP_MAX_PLANES) {
        fprintf(stderr, "glproxy-srv: image: bad num_planes=%u\n", a->num_planes);
        close(fd_in);
        return;
    }
    if (a->num_planes > 1) {


        fprintf(stderr, "glproxy-srv: image: num_planes=%u, using plane0 only\n",
                a->num_planes);
    }


    uint32_t use_fourcc = a->fourcc;
    const char *over = getenv("GLP_FOURCC_OVERRIDE");
    if (over) {
        uint32_t v = (uint32_t)strtoul(over, NULL, 0);
        if (v) {
            fprintf(stderr, "glproxy-srv: image: fourcc override 0x%x -> 0x%x\n",
                    use_fourcc, v);
            use_fourcc = v;
        }
    }
    EGLint attr[32];
    int n = 0;
    attr[n++] = EGL_WIDTH;                     attr[n++] = (EGLint)a->width;
    attr[n++] = EGL_HEIGHT;                    attr[n++] = (EGLint)a->height;
    attr[n++] = EGL_LINUX_DRM_FOURCC_EXT;      attr[n++] = (EGLint)use_fourcc;
    attr[n++] = EGL_DMA_BUF_PLANE0_FD_EXT;     attr[n++] = fd_in;
    attr[n++] = EGL_DMA_BUF_PLANE0_OFFSET_EXT; attr[n++] = (EGLint)a->plane_offset[0];
    attr[n++] = EGL_DMA_BUF_PLANE0_PITCH_EXT;  attr[n++] = (EGLint)a->plane_pitch[0];
    if (a->plane_modifier[0]) {
        attr[n++] = EGL_DMA_BUF_PLANE0_MODIFIER_LO_EXT;
        attr[n++] = (EGLint)(a->plane_modifier[0] & 0xffffffffu);
        attr[n++] = EGL_DMA_BUF_PLANE0_MODIFIER_HI_EXT;
        attr[n++] = (EGLint)(a->plane_modifier[0] >> 32);
    }
    attr[n++] = EGL_NONE;

    EGLDisplay dpy = p_eglGetCurrentDisplay();
    EGLImageKHR img = p_eglCreateImageKHR(dpy, EGL_NO_CONTEXT,
                                          EGL_LINUX_DMA_BUF_EXT, NULL, attr);
    close(fd_in);
    if (img == EGL_NO_IMAGE_KHR) {
        fprintf(stderr, "glproxy-srv: image: eglCreateImageKHR failed (fourcc=0x%x %ux%u)\n",
                a->fourcc, a->width, a->height);
        return;
    }
    uint64_t handle = slot_alloc(img);
    if (!handle) {
        p_eglDestroyImageKHR(dpy, img);
        fprintf(stderr, "glproxy-srv: image: slot table full\n");
        return;
    }
    out->status = 0;
    out->handle = handle;
    fprintf(stderr, "glproxy-srv: image: created %ux%u fourcc=0x%x "
            "stride=%u handle=%llu\n", a->width, a->height, a->fourcc,
            a->plane_pitch[0], (unsigned long long)handle);
}

void glp_image_destroy(uint64_t handle)
{
    if (load_funcs()) return;
    EGLImageKHR img = slot_get(handle);
    if (img == EGL_NO_IMAGE_KHR) return;
    p_eglDestroyImageKHR(p_eglGetCurrentDisplay(), img);
    slot_free(handle);
}

void glp_image_target_texture_2d(uint32_t target, uint64_t handle)
{
    if (load_funcs()) return;
    EGLImageKHR img = slot_get(handle);
    if (img == EGL_NO_IMAGE_KHR) {
        fprintf(stderr, "glproxy-srv: image: target_texture: bad handle %llu\n",
                (unsigned long long)handle);
        return;
    }
    p_glEGLImageTargetTexture2DOES(target, (GLeglImageOES)img);
    GLenum e = g_gl.glGetError();
    if (e != GL_NO_ERROR)
        fprintf(stderr, "glproxy-srv: image: target_texture handle=%llu "
                "GL error 0x%x\n", (unsigned long long)handle, e);
}

void glp_image_target_renderbuffer(uint32_t target, uint64_t handle)
{
    if (load_funcs()) return;
    EGLImageKHR img = slot_get(handle);
    if (img == EGL_NO_IMAGE_KHR) {
        fprintf(stderr, "glproxy-srv: image: target_renderbuffer: bad handle %llu\n",
                (unsigned long long)handle);
        return;
    }
    p_glEGLImageTargetRenderbufferStorageOES(target, (GLeglImageOES)img);
}
