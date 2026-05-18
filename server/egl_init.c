

#include "server.h"
#include "gl_funcs.h"
#include <EGL/egl.h>
#include <GLES3/gl32.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>

EGLDisplay g_dpy = EGL_NO_DISPLAY;
static EGLContext g_ctx = EGL_NO_CONTEXT;
static EGLSurface g_surf = EGL_NO_SURFACE;
static EGLConfig  g_cfg;

#define MALI_PATH "/vendor/lib64/egl/libGLES_mali.so"

#define EGL_FUNCS \
    X(eglGetDisplay,         EGLDisplay, (EGLNativeDisplayType)) \
    X(eglInitialize,         EGLBoolean, (EGLDisplay, EGLint*, EGLint*)) \
    X(eglQueryString,        const char*, (EGLDisplay, EGLint)) \
    X(eglChooseConfig,       EGLBoolean, (EGLDisplay, const EGLint*, EGLConfig*, EGLint, EGLint*)) \
    X(eglCreatePbufferSurface, EGLSurface, (EGLDisplay, EGLConfig, const EGLint*)) \
    X(eglCreateContext,      EGLContext, (EGLDisplay, EGLConfig, EGLContext, const EGLint*)) \
    X(eglMakeCurrent,        EGLBoolean, (EGLDisplay, EGLSurface, EGLSurface, EGLContext)) \
    X(eglGetProcAddress,     void*,      (const char*)) \
    X(eglGetError,           EGLint,     (void))

#define X(name, ret, args) static ret (*p_##name)args;
EGL_FUNCS
#undef X

static int load_egl(void *m)
{
    int missing = 0;
#define X(name, ret, args) \
    p_##name = dlsym(m, #name); \
    if (!p_##name) { fprintf(stderr, "glproxy-srv: missing %s\n", #name); missing++; }
    EGL_FUNCS
#undef X
    return missing;
}

#define CHK(expr) do { if (!(expr)) { \
    fprintf(stderr, "glproxy-srv: %s failed: 0x%x\n", #expr, p_eglGetError()); \
    return -1; } } while (0)


typedef int (*PFNEGLQUERYDMABUFFORMATSEXTPROC)(
    void *dpy, int max, int *formats, int *num);
typedef int (*PFNEGLQUERYDMABUFMODIFIERSEXTPROC)(
    void *dpy, int format, int max,
    uint64_t *mods, unsigned char *ext_only, int *num);

static PFNEGLQUERYDMABUFFORMATSEXTPROC   p_eglQueryDmaBufFormatsEXT;
static PFNEGLQUERYDMABUFMODIFIERSEXTPROC p_eglQueryDmaBufModifiersEXT;

int glp_egl_init(void)
{
    void *mali = dlopen(MALI_PATH, RTLD_NOW | RTLD_GLOBAL);
    if (!mali) {
        fprintf(stderr, "glproxy-srv: dlopen %s: %s\n", MALI_PATH, dlerror());
        return -1;
    }
    if (load_egl(mali) || glp_load_gl_funcs(mali)) {
        fprintf(stderr, "glproxy-srv: missing symbols, aborting\n");
        return -1;
    }

    g_dpy = p_eglGetDisplay(EGL_DEFAULT_DISPLAY);
    CHK(g_dpy != EGL_NO_DISPLAY);

    EGLint major, minor;
    CHK(p_eglInitialize(g_dpy, &major, &minor));
    fprintf(stderr, "glproxy-srv: EGL %d.%d, vendor=%s\n",
            major, minor, p_eglQueryString(g_dpy, EGL_VENDOR));

    EGLint cfg_attr[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, 0x00000040,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24, EGL_STENCIL_SIZE, 8,
        EGL_NONE
    };
    EGLConfig cfg;
    EGLint n;
    CHK(p_eglChooseConfig(g_dpy, cfg_attr, &cfg, 1, &n) && n);
    g_cfg = cfg;

    EGLint pb_attr[] = { EGL_WIDTH, 1, EGL_HEIGHT, 1, EGL_NONE };
    g_surf = p_eglCreatePbufferSurface(g_dpy, cfg, pb_attr);
    CHK(g_surf != EGL_NO_SURFACE);

    EGLint ctx_attr[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
    g_ctx = p_eglCreateContext(g_dpy, cfg, EGL_NO_CONTEXT, ctx_attr);
    CHK(g_ctx != EGL_NO_CONTEXT);

    CHK(p_eglMakeCurrent(g_dpy, g_surf, g_surf, g_ctx));


    const GLubyte *(*p_glGetString)(GLenum) = dlsym(mali, "glGetString");
    if (p_glGetString) {
        fprintf(stderr, "glproxy-srv: GL_VENDOR=%s\n",   p_glGetString(GL_VENDOR));
        fprintf(stderr, "glproxy-srv: GL_RENDERER=%s\n", p_glGetString(GL_RENDERER));
        fprintf(stderr, "glproxy-srv: GL_VERSION=%s\n",  p_glGetString(GL_VERSION));
    }


    g_gl.glClearColor(0.0f, 1.0f, 0.0f, 1.0f);
    g_gl.glClear(GL_COLOR_BUFFER_BIT);
    g_gl.glFinish();
    unsigned char px[4] = {0xAA, 0xAA, 0xAA, 0xAA};
    void (*p_glReadPixels)(GLint,GLint,GLsizei,GLsizei,GLenum,GLenum,void*) =
        dlsym(mali, "glReadPixels");
    if (p_glReadPixels) {
        p_glReadPixels(0, 0, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
        fprintf(stderr, "glproxy-srv: self-test pixel = %02x %02x %02x %02x "
                "(expect 00 ff 00 ff)\n", px[0], px[1], px[2], px[3]);
    }
    GLenum (*p_glGetError)(void) = dlsym(mali, "glGetError");
    if (p_glGetError)
        fprintf(stderr, "glproxy-srv: glGetError = 0x%x\n", p_glGetError());


    p_eglQueryDmaBufFormatsEXT =
        (PFNEGLQUERYDMABUFFORMATSEXTPROC)
            p_eglGetProcAddress("eglQueryDmaBufFormatsEXT");
    p_eglQueryDmaBufModifiersEXT =
        (PFNEGLQUERYDMABUFMODIFIERSEXTPROC)
            p_eglGetProcAddress("eglQueryDmaBufModifiersEXT");
    if (!p_eglQueryDmaBufFormatsEXT || !p_eglQueryDmaBufModifiersEXT)
        fprintf(stderr,
                "glproxy-srv: EGL_EXT_image_dma_buf_import_modifiers missing\n");
    return 0;
}


int glp_egl_make_thread_current(void)
{
    EGLint ctx_attr[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
    EGLContext ctx = p_eglCreateContext(g_dpy, g_cfg, g_ctx, ctx_attr);
    if (ctx == EGL_NO_CONTEXT) {
        fprintf(stderr, "glproxy-srv: per-thread eglCreateContext failed: 0x%x\n",
                p_eglGetError());
        return -1;
    }
    EGLint pb_attr[] = { EGL_WIDTH, 1, EGL_HEIGHT, 1, EGL_NONE };
    EGLSurface surf = p_eglCreatePbufferSurface(g_dpy, g_cfg, pb_attr);
    if (surf == EGL_NO_SURFACE) {
        fprintf(stderr, "glproxy-srv: per-thread eglCreatePbufferSurface failed: 0x%x\n",
                p_eglGetError());
        return -1;
    }
    if (!p_eglMakeCurrent(g_dpy, surf, surf, ctx)) {
        fprintf(stderr, "glproxy-srv: per-thread eglMakeCurrent failed: 0x%x\n",
                p_eglGetError());
        return -1;
    }
    return 0;
}

int glp_query_dmabuf_formats(int max, int32_t *out_formats)
{
    if (!p_eglQueryDmaBufFormatsEXT) return -1;
    int n = 0;
    if (!p_eglQueryDmaBufFormatsEXT(g_dpy, max, (int *)out_formats, &n))
        return -1;
    return n;
}

int glp_query_dmabuf_modifiers(uint32_t format, int max,
                               uint64_t *out_mods, uint8_t *out_ext)
{
    if (!p_eglQueryDmaBufModifiersEXT) return -1;
    int n = 0;
    if (!p_eglQueryDmaBufModifiersEXT(g_dpy, (int)format, max,
                                      out_mods, out_ext, &n))
        return -1;
    return n;
}
