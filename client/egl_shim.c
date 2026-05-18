

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include "glp_ext.h"


extern void glp_gbm_attach(void *native_window);
extern void glp_gbm_swap(void);


struct wl_display;
extern int  glp_wl_attach(void *native_window, struct wl_display *dpy);
extern void glp_wl_swap(void);


static struct wl_display *g_wl_display;


extern uint32_t glp_output_w, glp_output_h;

#define FAKE_DPY  ((EGLDisplay)(uintptr_t)0xDEADD15D)
#define FAKE_CFG_0 ((EGLConfig)(uintptr_t)0xC0FF1600)
#define FAKE_CFG_1 ((EGLConfig)(uintptr_t)0xC0FF1601)
#define FAKE_CTX  ((EGLContext)(uintptr_t)0xC07E0001)
#define FAKE_SURF ((EGLSurface)(uintptr_t)0xCFACE001)

static EGLint g_last_error = EGL_SUCCESS;

EGLDisplay eglGetDisplay(EGLNativeDisplayType d) {


    if (d != NULL) g_wl_display = (struct wl_display *)d;
    return FAKE_DPY;
}
EGLDisplay eglGetPlatformDisplay(EGLenum platform, void *native_display,
                                 const EGLAttrib *attrib_list)
{
    (void)platform; (void)attrib_list;


    if (native_display) g_wl_display = (struct wl_display *)native_display;
    return FAKE_DPY;
}


EGLDisplay eglGetPlatformDisplayEXT(EGLenum platform, void *native_display,
                                    const EGLint *attrib_list)
{
    (void)platform; (void)attrib_list;
    if (native_display) g_wl_display = (struct wl_display *)native_display;
    return FAKE_DPY;
}

EGLBoolean eglInitialize(EGLDisplay dpy, EGLint *major, EGLint *minor) {
    if (dpy != FAKE_DPY) { g_last_error = EGL_BAD_DISPLAY; return EGL_FALSE; }
    if (major) *major = 1;
    if (minor) *minor = 5;
    return EGL_TRUE;
}
EGLBoolean eglTerminate(EGLDisplay dpy) { (void)dpy; return EGL_TRUE; }
EGLBoolean eglReleaseThread(void) { return EGL_TRUE; }

const char *eglQueryString(EGLDisplay dpy, EGLint name) {


    int is_client = (dpy == EGL_NO_DISPLAY);
    switch (name) {
    case EGL_VENDOR:      return "glproxy";
    case EGL_VERSION:     return "1.5 glproxy-shim";
    case EGL_CLIENT_APIS: return "OpenGL_ES";
    case EGL_EXTENSIONS:
        if (is_client)
            return "EGL_EXT_platform_base "
                   "EGL_KHR_platform_gbm "
                   "EGL_MESA_platform_gbm "
                   "EGL_EXT_platform_wayland "
                   "EGL_KHR_platform_wayland "
                   "EGL_EXT_client_extensions "
                   "EGL_KHR_client_get_all_proc_addresses "
                   "EGL_KHR_create_context "
                   "EGL_KHR_no_config_context";


        return "EGL_KHR_image EGL_KHR_image_base "
               "EGL_EXT_image_dma_buf_import "
               "EGL_EXT_image_dma_buf_import_modifiers "
               "EGL_KHR_fence_sync "
               "EGL_KHR_wait_sync "
               "EGL_KHR_swap_buffers_with_damage "
               "EGL_EXT_swap_buffers_with_damage "
               "EGL_KHR_partial_update "
               "EGL_KHR_create_context "
               "EGL_KHR_create_context_no_error "
               "EGL_KHR_no_config_context "
               "EGL_KHR_surfaceless_context "
               "EGL_EXT_device_base "
               "EGL_EXT_device_query "


               "EGL_EXT_present_opaque";
    }
    return "";
}

EGLBoolean eglGetConfigs(EGLDisplay dpy, EGLConfig *configs,
                         EGLint config_size, EGLint *num_config) {
    (void)dpy;
    if (configs) {
        if (config_size > 0) configs[0] = FAKE_CFG_1;
        if (config_size > 1) configs[1] = FAKE_CFG_0;
    }
    if (num_config) *num_config = 2;
    return EGL_TRUE;
}
EGLBoolean eglChooseConfig(EGLDisplay dpy, const EGLint *attrib_list,
                           EGLConfig *configs, EGLint config_size,
                           EGLint *num_config) {
    (void)dpy;


    int wants_alpha = 0;
    if (attrib_list) {
        for (const EGLint *a = attrib_list; *a != EGL_NONE; a += 2) {
            if (a[0] == EGL_ALPHA_SIZE && a[1] > 0) wants_alpha = 1;
        }
    }
    if (configs) {
        if (config_size > 0) configs[0] = FAKE_CFG_1;
        if (!wants_alpha && config_size > 1) configs[1] = FAKE_CFG_0;
    }
    if (num_config) *num_config = wants_alpha ? 1 : 2;
    if (getenv("GLP_EGL_TRACE")) {
        fprintf(stderr, "eglChooseConfig: wants_alpha=%d -> %d configs\n",
                wants_alpha, wants_alpha ? 1 : 2);
        if (attrib_list)
            for (const EGLint *a = attrib_list; *a != EGL_NONE; a += 2)
                fprintf(stderr, "  attrib 0x%04x = %d\n", a[0], a[1]);
    }
    return EGL_TRUE;
}
EGLBoolean eglGetConfigAttrib(EGLDisplay dpy, EGLConfig cfg,
                              EGLint attribute, EGLint *value) {
    (void)dpy;
    if (!value) return EGL_FALSE;
    int is_argb = (cfg == FAKE_CFG_1);
    if (getenv("GLP_EGL_TRACE"))
        fprintf(stderr, "eglGetConfigAttrib(cfg=%s, 0x%x)\n",
                is_argb ? "ARGB" : "XRGB", attribute);
    switch (attribute) {
    case EGL_RED_SIZE: case EGL_GREEN_SIZE:
    case EGL_BLUE_SIZE: case EGL_ALPHA_SIZE:
        *value = 8;  return EGL_TRUE;
    case EGL_DEPTH_SIZE:   *value = 24; return EGL_TRUE;
    case EGL_STENCIL_SIZE: *value = 8;  return EGL_TRUE;
    case EGL_BUFFER_SIZE:  *value = 32; return EGL_TRUE;
    case EGL_SAMPLES:      *value = 0;  return EGL_TRUE;
    case EGL_SAMPLE_BUFFERS: *value = 0; return EGL_TRUE;
    case EGL_SURFACE_TYPE: *value = EGL_WINDOW_BIT | EGL_PBUFFER_BIT; return EGL_TRUE;
    case EGL_RENDERABLE_TYPE:


        *value = 0x8 | 0x1 | 0x4 | 0x40; return EGL_TRUE;
    case EGL_CONFORMANT:   *value = 0x8 | 0x4 | 0x40; return EGL_TRUE;
    case EGL_NATIVE_VISUAL_ID:

        *value = is_argb ? 0x34325241 : 0x34325258;
        return EGL_TRUE;
    case EGL_NATIVE_RENDERABLE:   *value = EGL_TRUE; return EGL_TRUE;
    case EGL_CONFIG_ID:    *value = is_argb ? 2 : 1; return EGL_TRUE;
    case EGL_CONFIG_CAVEAT:*value = EGL_NONE; return EGL_TRUE;
    case EGL_BIND_TO_TEXTURE_RGB:  *value = EGL_FALSE; return EGL_TRUE;
    case EGL_BIND_TO_TEXTURE_RGBA: *value = EGL_FALSE; return EGL_TRUE;
    }
    *value = 0;
    return EGL_TRUE;
}

EGLContext eglCreateContext(EGLDisplay dpy, EGLConfig cfg, EGLContext share,
                            const EGLint *attrib_list) {
    (void)dpy; (void)cfg; (void)share; (void)attrib_list;
    return FAKE_CTX;
}
EGLBoolean eglDestroyContext(EGLDisplay dpy, EGLContext ctx)
{ (void)dpy; (void)ctx; return EGL_TRUE; }

EGLSurface eglCreateWindowSurface(EGLDisplay dpy, EGLConfig cfg,
                                  EGLNativeWindowType win, const EGLint *attribs)
{
    (void)dpy; (void)cfg; (void)attribs;


    if (!glp_wl_attach((void *)win, g_wl_display))
        glp_gbm_attach((void *)win);
    return FAKE_SURF;
}
EGLSurface eglCreatePbufferSurface(EGLDisplay dpy, EGLConfig cfg,
                                   const EGLint *attribs)
{ (void)dpy; (void)cfg; (void)attribs; return FAKE_SURF; }
EGLBoolean eglDestroySurface(EGLDisplay dpy, EGLSurface s)
{ (void)dpy; (void)s; return EGL_TRUE; }

EGLBoolean eglMakeCurrent(EGLDisplay dpy, EGLSurface draw,
                          EGLSurface read, EGLContext ctx)
{ (void)dpy; (void)draw; (void)read; (void)ctx; return EGL_TRUE; }
EGLContext eglGetCurrentContext(void)              { return FAKE_CTX; }
EGLDisplay eglGetCurrentDisplay(void)              { return FAKE_DPY; }
EGLSurface eglGetCurrentSurface(EGLint readdraw)   { (void)readdraw; return FAKE_SURF; }

EGLBoolean eglSwapBuffers(EGLDisplay dpy, EGLSurface s) {
    (void)dpy; (void)s;
    glp_present();
    glp_wl_swap();
    glp_gbm_swap();
    return EGL_TRUE;
}
EGLBoolean eglSwapInterval(EGLDisplay dpy, EGLint interval)
{ (void)dpy; (void)interval; return EGL_TRUE; }

EGLBoolean eglQueryContext(EGLDisplay dpy, EGLContext ctx,
                           EGLint attribute, EGLint *value)
{
    (void)dpy; (void)ctx;
    if (!value) return EGL_FALSE;
    switch (attribute) {
    case EGL_CONFIG_ID:           *value = 1; return EGL_TRUE;
    case EGL_CONTEXT_CLIENT_TYPE: *value = EGL_OPENGL_ES_API; return EGL_TRUE;
    case EGL_CONTEXT_CLIENT_VERSION: *value = 3; return EGL_TRUE;
    case EGL_RENDER_BUFFER:       *value = EGL_BACK_BUFFER; return EGL_TRUE;
    }
    *value = 0; return EGL_TRUE;
}

EGLBoolean eglCopyBuffers(EGLDisplay dpy, EGLSurface surf, EGLNativePixmapType target)
{ (void)dpy; (void)surf; (void)target; return EGL_FALSE; }

EGLBoolean eglQuerySurface(EGLDisplay dpy, EGLSurface surf,
                           EGLint attribute, EGLint *value) {
    (void)dpy; (void)surf;
    if (!value) return EGL_FALSE;


    switch (attribute) {
    case EGL_WIDTH:  *value = (EGLint)glp_output_w; return EGL_TRUE;
    case EGL_HEIGHT: *value = (EGLint)glp_output_h; return EGL_TRUE;
    case EGL_CONFIG_ID: *value = 1; return EGL_TRUE;
    case EGL_TEXTURE_FORMAT: *value = EGL_NO_TEXTURE; return EGL_TRUE;
    case EGL_TEXTURE_TARGET: *value = EGL_NO_TEXTURE; return EGL_TRUE;
    case EGL_SWAP_BEHAVIOR:  *value = EGL_BUFFER_DESTROYED; return EGL_TRUE;
    case EGL_RENDER_BUFFER:  *value = EGL_BACK_BUFFER; return EGL_TRUE;
    case EGL_VG_ALPHA_FORMAT: *value = EGL_VG_ALPHA_FORMAT_NONPRE; return EGL_TRUE;
    case EGL_VG_COLORSPACE:   *value = EGL_VG_COLORSPACE_sRGB; return EGL_TRUE;
    }
    *value = 0;
    return EGL_TRUE;
}

EGLBoolean eglWaitClient(void) { return EGL_TRUE; }
EGLBoolean eglWaitGL(void)     { return EGL_TRUE; }
EGLBoolean eglWaitNative(EGLint engine) { (void)engine; return EGL_TRUE; }

EGLBoolean eglBindAPI(EGLenum api) { (void)api; return EGL_TRUE; }
EGLenum    eglQueryAPI(void)       { return EGL_OPENGL_ES_API; }


#include "transport.h"
#include "glproxy_proto.h"

struct glp_egl_image {
    uint64_t magic;
    uint64_t handle;
};
#define GLP_IMAGE_MAGIC 0x474C50494D414745ULL

static EGLint find_attr(const EGLint *list, EGLint key, EGLint dflt) {
    if (!list) return dflt;
    for (const EGLint *a = list; *a != EGL_NONE; a += 2)
        if (a[0] == key) return a[1];
    return dflt;
}

EGLImageKHR eglCreateImageKHR(EGLDisplay dpy, EGLContext ctx, EGLenum target,
                              EGLClientBuffer buffer, const EGLint *attrib_list)
{
    (void)dpy; (void)ctx;
    fprintf(stderr, "glproxy: eglCreateImageKHR target=0x%x buffer=%p\n",
            target, buffer);
    if (attrib_list) {
        for (const EGLint *a = attrib_list; *a != EGL_NONE; a += 2)
            fprintf(stderr, "  0x%04x = %d (0x%x)\n", a[0], a[1], a[1]);
    }
    if (target != EGL_LINUX_DMA_BUF_EXT) {
        return EGL_NO_IMAGE_KHR;
    }
    if (buffer != NULL) {

        return EGL_NO_IMAGE_KHR;
    }

    struct glp_create_image_dmabuf_args args = {0};
    args.width  = (uint32_t)find_attr(attrib_list, EGL_WIDTH, 0);
    args.height = (uint32_t)find_attr(attrib_list, EGL_HEIGHT, 0);
    args.fourcc = (uint32_t)find_attr(attrib_list, EGL_LINUX_DRM_FOURCC_EXT, 0);

    int fd = -1;
    EGLint plane_keys_fd[]     = { EGL_DMA_BUF_PLANE0_FD_EXT,
                                   EGL_DMA_BUF_PLANE1_FD_EXT,
                                   EGL_DMA_BUF_PLANE2_FD_EXT,
                                   EGL_DMA_BUF_PLANE3_FD_EXT };
    EGLint plane_keys_off[]    = { EGL_DMA_BUF_PLANE0_OFFSET_EXT,
                                   EGL_DMA_BUF_PLANE1_OFFSET_EXT,
                                   EGL_DMA_BUF_PLANE2_OFFSET_EXT,
                                   EGL_DMA_BUF_PLANE3_OFFSET_EXT };
    EGLint plane_keys_pitch[]  = { EGL_DMA_BUF_PLANE0_PITCH_EXT,
                                   EGL_DMA_BUF_PLANE1_PITCH_EXT,
                                   EGL_DMA_BUF_PLANE2_PITCH_EXT,
                                   EGL_DMA_BUF_PLANE3_PITCH_EXT };
    EGLint plane_keys_mod_lo[] = { EGL_DMA_BUF_PLANE0_MODIFIER_LO_EXT,
                                   EGL_DMA_BUF_PLANE1_MODIFIER_LO_EXT,
                                   EGL_DMA_BUF_PLANE2_MODIFIER_LO_EXT,
                                   EGL_DMA_BUF_PLANE3_MODIFIER_LO_EXT };
    EGLint plane_keys_mod_hi[] = { EGL_DMA_BUF_PLANE0_MODIFIER_HI_EXT,
                                   EGL_DMA_BUF_PLANE1_MODIFIER_HI_EXT,
                                   EGL_DMA_BUF_PLANE2_MODIFIER_HI_EXT,
                                   EGL_DMA_BUF_PLANE3_MODIFIER_HI_EXT };

    int n = 0;
    for (int i = 0; i < GLP_MAX_PLANES; i++) {
        EGLint pfd = find_attr(attrib_list, plane_keys_fd[i], -1);
        if (pfd < 0) break;
        if (i == 0) fd = pfd;
        args.plane_offset[i] = (uint32_t)find_attr(attrib_list, plane_keys_off[i], 0);
        args.plane_pitch[i]  = (uint32_t)find_attr(attrib_list, plane_keys_pitch[i], 0);
        uint64_t lo = (uint32_t)find_attr(attrib_list, plane_keys_mod_lo[i], 0);
        uint64_t hi = (uint32_t)find_attr(attrib_list, plane_keys_mod_hi[i], 0);
        args.plane_modifier[i] = lo | (hi << 32);
        n++;
    }
    args.num_planes = (uint32_t)n;
    if (n == 0 || fd < 0 || args.width == 0 || args.height == 0) {
        if (getenv("GLP_EGL_TRACE"))
            fprintf(stderr, "eglCreateImageKHR: missing required attribs\n");
        return EGL_NO_IMAGE_KHR;
    }

    struct glp_create_image_reply reply = {0};
    glp_call_fd(OP_glp_create_image_dmabuf, fd, &args, sizeof(args),
                &reply, sizeof(reply));
    if (reply.status != 0 || reply.handle == 0) {
        if (getenv("GLP_EGL_TRACE"))
            fprintf(stderr, "eglCreateImageKHR: server returned status=%d\n",
                    reply.status);
        return EGL_NO_IMAGE_KHR;
    }
    struct glp_egl_image *img = malloc(sizeof(*img));
    if (!img) return EGL_NO_IMAGE_KHR;
    img->magic  = GLP_IMAGE_MAGIC;
    img->handle = reply.handle;
    return (EGLImageKHR)img;
}

EGLBoolean eglDestroyImageKHR(EGLDisplay dpy, EGLImageKHR image)
{
    (void)dpy;
    struct glp_egl_image *img = (struct glp_egl_image *)image;
    if (!img || img->magic != GLP_IMAGE_MAGIC) return EGL_FALSE;
    struct glp_destroy_image_args args = { .handle = img->handle };
    int32_t rc = -1;
    glp_call(OP_glp_destroy_image, &args, sizeof(args), &rc, sizeof(rc));
    img->magic = 0;
    free(img);
    return EGL_TRUE;
}

EGLSyncKHR eglCreateSyncKHR(EGLDisplay dpy, EGLenum type, const EGLint *attrib_list)
{ (void)dpy; (void)type; (void)attrib_list; return EGL_NO_SYNC_KHR; }

EGLBoolean eglDestroySyncKHR(EGLDisplay dpy, EGLSyncKHR sync)
{ (void)dpy; (void)sync; return EGL_TRUE; }

EGLint eglClientWaitSyncKHR(EGLDisplay dpy, EGLSyncKHR sync, EGLint flags, EGLTimeKHR to)
{ (void)dpy; (void)sync; (void)flags; (void)to; return EGL_CONDITION_SATISFIED_KHR; }

EGLBoolean eglWaitSyncKHR(EGLDisplay dpy, EGLSyncKHR sync, EGLint flags)
{ (void)dpy; (void)sync; (void)flags; return EGL_TRUE; }

EGLint eglDupNativeFenceFDANDROID(EGLDisplay dpy, EGLSyncKHR sync)
{ (void)dpy; (void)sync; return -1;  }


typedef void (*GLDEBUGPROC)(GLenum source, GLenum type, GLuint id,
                            GLenum severity, GLsizei length,
                            const GLchar *message, const void *userParam);
void glDebugMessageCallbackKHR(GLDEBUGPROC cb, const void *userParam)
{ (void)cb; (void)userParam; }
void glDebugMessageCallback(GLDEBUGPROC cb, const void *userParam)
{ (void)cb; (void)userParam; }
void glDebugMessageControlKHR(GLenum source, GLenum type, GLenum severity,
                              GLsizei count, const GLuint *ids, GLboolean enabled)
{ (void)source; (void)type; (void)severity; (void)count; (void)ids; (void)enabled; }
void glDebugMessageControl(GLenum source, GLenum type, GLenum severity,
                           GLsizei count, const GLuint *ids, GLboolean enabled)
{ (void)source; (void)type; (void)severity; (void)count; (void)ids; (void)enabled; }
void glDebugMessageInsertKHR(GLenum source, GLenum type, GLuint id,
                             GLenum severity, GLsizei length, const GLchar *buf)
{ (void)source; (void)type; (void)id; (void)severity; (void)length; (void)buf; }
GLuint glGetDebugMessageLogKHR(GLuint count, GLsizei bufSize, GLenum *sources,
                               GLenum *types, GLuint *ids, GLenum *severities,
                               GLsizei *lengths, GLchar *messageLog)
{ (void)count; (void)bufSize; (void)sources; (void)types; (void)ids;
  (void)severities; (void)lengths; (void)messageLog; return 0; }
void glPushDebugGroupKHR(GLenum source, GLuint id, GLsizei length, const GLchar *m)
{ (void)source; (void)id; (void)length; (void)m; }
void glPopDebugGroupKHR(void) {}
void glObjectLabelKHR(GLenum identifier, GLuint name, GLsizei length, const GLchar *label)
{ (void)identifier; (void)name; (void)length; (void)label; }
void glGetObjectLabelKHR(GLenum identifier, GLuint name, GLsizei bufSize,
                         GLsizei *length, GLchar *label)
{ (void)identifier; (void)name; (void)bufSize; if (length) *length = 0;
  if (label && bufSize > 0) label[0] = 0; }

static void image_target(uint16_t op, GLenum target, GLeglImageOES image)
{
    struct glp_egl_image *img = (struct glp_egl_image *)image;
    if (!img || img->magic != GLP_IMAGE_MAGIC) return;
    struct glp_image_target_args args = {
        .target = (uint32_t)target, .pad = 0, .handle = img->handle,
    };
    glp_send_cmd(op, 0, &args, sizeof(args));
}

void glEGLImageTargetTexture2DOES(GLenum target, GLeglImageOES image)
{ image_target(OP_glEGLImageTargetTexture2DOES, target, image); }

void glEGLImageTargetRenderbufferStorageOES(GLenum target, GLeglImageOES image)
{ image_target(OP_glEGLImageTargetRenderbufferStorageOES, target, image); }


static __thread const char *g_missing_gl_name;
static void glproxy_missing_gl_stub(void) {
    fprintf(stderr, "glproxy: STUB CALLED for unimplemented GL fn '%s'\n",
            g_missing_gl_name ? g_missing_gl_name : "(unknown)");
    abort();
}

__eglMustCastToProperFunctionPointerType
eglGetProcAddress(const char *procname) {
    if (!procname) return NULL;


    void *p = dlsym(RTLD_DEFAULT, procname);
    if (p) return (__eglMustCastToProperFunctionPointerType)p;


    if (procname[0] == 'g' && procname[1] == 'l') {
        g_missing_gl_name = procname;
        return (__eglMustCastToProperFunctionPointerType)glproxy_missing_gl_stub;
    }
    return NULL;
}


EGLImage eglCreateImage(EGLDisplay dpy, EGLContext ctx, EGLenum target,
                        EGLClientBuffer buffer, const EGLAttrib *attrib_list)
{


    EGLint stack[128];
    int n = 0;
    if (attrib_list) {
        while (attrib_list[n] != EGL_NONE && n < 126) {
            stack[n] = (EGLint)attrib_list[n];
            n++;
        }
    }
    stack[n] = EGL_NONE;
    return (EGLImage)eglCreateImageKHR(dpy, ctx, target, buffer, stack);
}
EGLBoolean eglDestroyImage(EGLDisplay dpy, EGLImage image)
{ return eglDestroyImageKHR(dpy, (EGLImageKHR)image); }


EGLSync eglCreateSync(EGLDisplay dpy, EGLenum type, const EGLAttrib *attrib_list)
{ (void)dpy; (void)type; (void)attrib_list; return EGL_NO_SYNC; }

EGLBoolean eglDestroySync(EGLDisplay dpy, EGLSync sync)
{ (void)dpy; (void)sync; return EGL_TRUE; }

EGLint eglClientWaitSync(EGLDisplay dpy, EGLSync sync,
                         EGLint flags, EGLTime timeout)
{ (void)dpy; (void)sync; (void)flags; (void)timeout;
  return EGL_CONDITION_SATISFIED; }

EGLBoolean eglWaitSync(EGLDisplay dpy, EGLSync sync, EGLint flags)
{ (void)dpy; (void)sync; (void)flags; return EGL_TRUE; }

EGLBoolean eglGetSyncAttrib(EGLDisplay dpy, EGLSync sync,
                            EGLint attribute, EGLAttrib *value)
{
    (void)dpy; (void)sync;
    if (!value) return EGL_FALSE;
    switch (attribute) {
    case EGL_SYNC_TYPE:      *value = EGL_SYNC_FENCE; return EGL_TRUE;
    case EGL_SYNC_STATUS:    *value = EGL_SIGNALED;   return EGL_TRUE;
    case EGL_SYNC_CONDITION: *value = EGL_SYNC_PRIOR_COMMANDS_COMPLETE;
                             return EGL_TRUE;
    }
    *value = EGL_NONE;
    return EGL_TRUE;
}


EGLSurface eglCreatePlatformWindowSurface(EGLDisplay dpy, EGLConfig cfg,
                                          void *native_window,
                                          const EGLAttrib *attrib_list)
{
    (void)attrib_list;
    return eglCreateWindowSurface(dpy, cfg,
                                  (EGLNativeWindowType)native_window, NULL);
}


EGLSurface eglCreatePlatformWindowSurfaceEXT(EGLDisplay dpy, EGLConfig cfg,
                                             void *native_window,
                                             const EGLint *attrib_list)
{
    (void)attrib_list;
    return eglCreateWindowSurface(dpy, cfg,
                                  (EGLNativeWindowType)native_window, NULL);
}


EGLBoolean eglSwapBuffersWithDamageKHR(EGLDisplay dpy, EGLSurface surface,
                                       EGLint *rects, EGLint n_rects)
{ (void)rects; (void)n_rects; return eglSwapBuffers(dpy, surface); }

EGLBoolean eglSwapBuffersWithDamageEXT(EGLDisplay dpy, EGLSurface surface,
                                       EGLint *rects, EGLint n_rects)
{ (void)rects; (void)n_rects; return eglSwapBuffers(dpy, surface); }


EGLBoolean eglSetDamageRegionKHR(EGLDisplay dpy, EGLSurface surface,
                                 EGLint *rects, EGLint n_rects)
{ (void)dpy; (void)surface; (void)rects; (void)n_rects; return EGL_TRUE; }


#include "transport.h"
#include "glproxy_proto.h"

EGLBoolean eglQueryDmaBufFormatsEXT(EGLDisplay dpy, EGLint max_formats,
                                    EGLint *formats, EGLint *num_formats)
{
    (void)dpy;
    struct glp_query_formats_reply reply;
    memset(&reply, 0, sizeof(reply));
    glp_call(OP_glp_query_dmabuf_formats, NULL, 0, &reply, sizeof(reply));
    if (reply.num_formats < 0) return EGL_FALSE;
    if (num_formats) *num_formats = reply.num_formats;
    if (formats && max_formats > 0) {
        int n = reply.num_formats < max_formats ? reply.num_formats : max_formats;
        memcpy(formats, reply.formats, (size_t)n * sizeof(EGLint));
    }
    return EGL_TRUE;
}

EGLBoolean eglQueryDmaBufModifiersEXT(EGLDisplay dpy, EGLint format,
                                      EGLint max_modifiers,
                                      EGLuint64KHR *modifiers,
                                      EGLBoolean *external_only,
                                      EGLint *num_modifiers)
{
    (void)dpy;
    struct glp_query_modifiers_args args = { .format = (uint32_t)format, .pad = 0 };
    struct glp_query_modifiers_reply reply;
    memset(&reply, 0, sizeof(reply));
    glp_call(OP_glp_query_dmabuf_modifiers, &args, sizeof(args),
             &reply, sizeof(reply));
    if (reply.num_modifiers < 0) return EGL_FALSE;
    if (num_modifiers) *num_modifiers = reply.num_modifiers;
    if (reply.num_modifiers > 0 && modifiers && max_modifiers > 0) {
        int n = reply.num_modifiers < max_modifiers
                ? reply.num_modifiers : max_modifiers;
        memcpy(modifiers, reply.modifiers, (size_t)n * sizeof(EGLuint64KHR));
        if (external_only)
            for (int i = 0; i < n; i++)
                external_only[i] = reply.external_only[i];
    }
    return EGL_TRUE;
}


static char g_fake_device = 0;
#define FAKE_DEVICE ((EGLDeviceEXT)&g_fake_device)

EGLBoolean eglQueryDisplayAttribEXT(EGLDisplay dpy, EGLint attribute, EGLAttrib *value)
{
    (void)dpy;
    if (!value) return EGL_FALSE;
    if (attribute == EGL_DEVICE_EXT) { *value = (EGLAttrib)FAKE_DEVICE; return EGL_TRUE; }
    return EGL_FALSE;
}

EGLBoolean eglQueryDeviceAttribEXT(EGLDeviceEXT device, EGLint attribute, EGLAttrib *value)
{
    (void)device; (void)attribute;
    if (value) *value = 0;
    return EGL_FALSE;
}

const char *eglQueryDeviceStringEXT(EGLDeviceEXT device, EGLint name)
{
    (void)device;
    if (name == EGL_EXTENSIONS) return "";
    return NULL;
}

EGLBoolean eglQueryDevicesEXT(EGLint max_devices, EGLDeviceEXT *devices, EGLint *num_devices)
{
    if (num_devices) *num_devices = 1;
    if (devices && max_devices > 0) devices[0] = FAKE_DEVICE;
    return EGL_TRUE;
}


EGLBoolean eglSignalSyncKHR(EGLDisplay dpy, EGLSyncKHR sync, EGLenum mode)
{ (void)dpy; (void)sync; (void)mode; return EGL_TRUE; }


EGLBoolean eglGetSyncAttribKHR(EGLDisplay dpy, EGLSyncKHR sync,
                               EGLint attribute, EGLint *value)
{
    (void)dpy; (void)sync;
    if (!value) return EGL_FALSE;
    switch (attribute) {
    case EGL_SYNC_TYPE_KHR:      *value = EGL_SYNC_FENCE_KHR; return EGL_TRUE;
    case EGL_SYNC_STATUS_KHR:    *value = EGL_SIGNALED_KHR;   return EGL_TRUE;
    case EGL_SYNC_CONDITION_KHR: *value = EGL_SYNC_PRIOR_COMMANDS_COMPLETE_KHR;
                                 return EGL_TRUE;
    }
    *value = EGL_NONE;
    return EGL_TRUE;
}

EGLint eglGetError(void) {
    EGLint e = g_last_error;
    g_last_error = EGL_SUCCESS;
    return e;
}
