

#include "server.h"
#include "gl_funcs.h"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2ext.h>
#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static EGLDisplay (*p_eglGetCurrentDisplay)(void);
static EGLContext (*p_eglGetCurrentContext)(void);
static EGLImageKHR (*p_eglCreateImageKHR)(EGLDisplay, EGLContext, EGLenum,
                                           EGLClientBuffer, const EGLint *);
static EGLBoolean  (*p_eglDestroyImageKHR)(EGLDisplay, EGLImageKHR);
static void (*p_glEGLImageTargetTexture2DOES)(GLenum, GLeglImageOES);

static pthread_once_t dmabuf_funcs_once = PTHREAD_ONCE_INIT;
static int dmabuf_funcs_load_failed;


static __thread EGLImageKHR g_image = EGL_NO_IMAGE_KHR;
static __thread GLuint g_tex, g_fbo;
static __thread GLuint g_render_tex, g_render_fbo;
static __thread GLuint g_render_depth_rbo;
static __thread uint32_t g_output_w, g_output_h;


static GLuint g_swizzle_prog, g_identity_prog, g_quad_vbo;
static pthread_once_t swizzle_prog_once = PTHREAD_ONCE_INIT;
static int swizzle_prog_failed;


static __thread int g_use_identity_blit = 0;
void glp_set_thread_identity_blit(int v) { g_use_identity_blit = v ? 1 : 0; }


GLuint glp_current_render_fbo(void) { return g_render_fbo; }


static const char *swizzle_vert_src =
    "attribute vec2 pos;\n"
    "varying vec2 v_uv;\n"
    "void main() {\n"
    "    gl_Position = vec4(pos, 0.0, 1.0);\n"
    "    v_uv = pos * 0.5 + 0.5;\n"
    "}\n";

static const char *swizzle_frag_src =
    "precision mediump float;\n"
    "uniform sampler2D tex;\n"
    "varying vec2 v_uv;\n"
    "void main() {\n"
    "    vec4 c = texture2D(tex, v_uv);\n"
    "    gl_FragColor = vec4(c.a, c.b, c.g, c.r);\n"
    "}\n";


static const char *identity_frag_src =
    "precision mediump float;\n"
    "uniform sampler2D tex;\n"
    "varying vec2 v_uv;\n"
    "void main() {\n"
    "    gl_FragColor = texture2D(tex, v_uv);\n"
    "}\n";

static void load_dmabuf_funcs_once(void)
{
    void *m = dlopen("/vendor/lib64/egl/libGLES_mali.so", RTLD_NOW | RTLD_NOLOAD);
    if (!m) m = dlopen("/vendor/lib64/egl/libGLES_mali.so", RTLD_NOW | RTLD_GLOBAL);
    if (!m) {
        fprintf(stderr, "glproxy-srv: dmabuf: dlopen mali: %s\n", dlerror());
        dmabuf_funcs_load_failed = 1;
        return;
    }
#define LOAD(name) p_##name = dlsym(m, #name); \
    if (!p_##name) { \
        fprintf(stderr, "glproxy-srv: dmabuf: missing %s\n", #name); \
        dmabuf_funcs_load_failed = 1; return; }
    LOAD(eglGetCurrentDisplay);
    LOAD(eglGetCurrentContext);
    LOAD(eglCreateImageKHR);
    LOAD(eglDestroyImageKHR);
    LOAD(glEGLImageTargetTexture2DOES);
#undef LOAD
}

static int load_dmabuf_funcs(void)
{
    pthread_once(&dmabuf_funcs_once, load_dmabuf_funcs_once);
    return dmabuf_funcs_load_failed ? -1 : 0;
}

static GLuint compile_shader(GLenum type, const char *src)
{
    GLuint s = g_gl.glCreateShader(type);
    g_gl.glShaderSource(s, 1, &src, NULL);
    g_gl.glCompileShader(s);
    GLint ok = 0;
    g_gl.glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) fprintf(stderr, "glproxy-srv: swizzle shader compile failed type=0x%x\n", type);
    return s;
}

static GLuint link_blit_program(const char *frag_src, const char *tag) {
    GLuint vs = compile_shader(GL_VERTEX_SHADER,   swizzle_vert_src);
    GLuint fs = compile_shader(GL_FRAGMENT_SHADER, frag_src);
    GLuint p  = g_gl.glCreateProgram();
    g_gl.glAttachShader(p, vs);
    g_gl.glAttachShader(p, fs);
    g_gl.glBindAttribLocation(p, 0, "pos");
    g_gl.glLinkProgram(p);
    GLint ok = 0;
    g_gl.glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        fprintf(stderr, "glproxy-srv: %s link failed\n", tag);
        return 0;
    }
    g_gl.glDeleteShader(vs);
    g_gl.glDeleteShader(fs);
    GLint loc = g_gl.glGetUniformLocation(p, "tex");
    g_gl.glUseProgram(p);
    g_gl.glUniform1i(loc, 0);
    return p;
}

static void init_swizzle_prog_once(void)
{


    g_swizzle_prog  = link_blit_program(swizzle_frag_src,  "panel-swizzle");
    g_identity_prog = link_blit_program(identity_frag_src, "identity");
    if (!g_swizzle_prog || !g_identity_prog) {
        swizzle_prog_failed = 1;
        return;
    }
    static const GLfloat quad[] = { -1,-1, 1,-1, -1,1, 1,1 };
    g_gl.glGenBuffers(1, &g_quad_vbo);
    g_gl.glBindBuffer(GL_ARRAY_BUFFER, g_quad_vbo);
    g_gl.glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
    g_gl.glBindBuffer(GL_ARRAY_BUFFER, 0);
}

static int init_swizzle(uint32_t w, uint32_t h)
{
    pthread_once(&swizzle_prog_once, init_swizzle_prog_once);
    if (swizzle_prog_failed) return -1;


    if (g_render_fbo && g_render_tex && g_output_w == w && g_output_h == h) {
        return 0;
    }
    if (g_render_fbo)       g_gl.glDeleteFramebuffers(1,  &g_render_fbo);
    if (g_render_tex)       g_gl.glDeleteTextures(1,      &g_render_tex);
    if (g_render_depth_rbo) g_gl.glDeleteRenderbuffers(1, &g_render_depth_rbo);

    g_gl.glGenTextures(1, &g_render_tex);
    g_gl.glBindTexture(GL_TEXTURE_2D, g_render_tex);
    g_gl.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, (GLsizei)w, (GLsizei)h,
                      0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    g_gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    g_gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    g_gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    g_gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);


    g_gl.glGenRenderbuffers(1, &g_render_depth_rbo);
    g_gl.glBindRenderbuffer(GL_RENDERBUFFER, g_render_depth_rbo);
    g_gl.glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16,
                               (GLsizei)w, (GLsizei)h);

    g_gl.glGenFramebuffers(1, &g_render_fbo);
    g_gl.glBindFramebuffer(GL_FRAMEBUFFER, g_render_fbo);
    g_gl.glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                GL_TEXTURE_2D, g_render_tex, 0);
    g_gl.glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                                   GL_RENDERBUFFER, g_render_depth_rbo);
    GLenum st = g_gl.glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (st != GL_FRAMEBUFFER_COMPLETE) {
        fprintf(stderr, "glproxy-srv: render FBO incomplete 0x%x\n", st);
        return -1;
    }
    return 0;
}

int glp_set_output_dmabuf(int fd, uint32_t w, uint32_t h,
                          uint32_t stride, uint32_t fourcc)
{
    if (load_dmabuf_funcs()) return -1;
    EGLDisplay dpy = p_eglGetCurrentDisplay();

    if (g_image != EGL_NO_IMAGE_KHR) {
        p_eglDestroyImageKHR(dpy, g_image);
        g_image = EGL_NO_IMAGE_KHR;
    }
    if (g_tex) { g_gl.glDeleteTextures(1,     &g_tex); g_tex = 0; }
    if (g_fbo) { g_gl.glDeleteFramebuffers(1, &g_fbo); g_fbo = 0; }

    EGLint attr[] = {
        EGL_WIDTH,                     (EGLint)w,
        EGL_HEIGHT,                    (EGLint)h,
        EGL_LINUX_DRM_FOURCC_EXT,      (EGLint)fourcc,
        EGL_DMA_BUF_PLANE0_FD_EXT,     fd,
        EGL_DMA_BUF_PLANE0_OFFSET_EXT, 0,
        EGL_DMA_BUF_PLANE0_PITCH_EXT,  (EGLint)stride,
        EGL_NONE
    };
    g_image = p_eglCreateImageKHR(dpy, EGL_NO_CONTEXT,
                                  EGL_LINUX_DMA_BUF_EXT, NULL, attr);
    close(fd);
    if (g_image == EGL_NO_IMAGE_KHR) {
        fprintf(stderr, "glproxy-srv: dmabuf: eglCreateImageKHR failed\n");
        return -1;
    }


    g_gl.glGenTextures(1, &g_tex);
    g_gl.glBindTexture(GL_TEXTURE_2D, g_tex);
    p_glEGLImageTargetTexture2DOES(GL_TEXTURE_2D, (GLeglImageOES)g_image);
    g_gl.glGenFramebuffers(1, &g_fbo);
    g_gl.glBindFramebuffer(GL_FRAMEBUFFER, g_fbo);
    g_gl.glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                GL_TEXTURE_2D, g_tex, 0);
    GLenum st = g_gl.glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (st != GL_FRAMEBUFFER_COMPLETE) {
        fprintf(stderr, "glproxy-srv: output FBO incomplete 0x%x\n", st);
        return -1;
    }

    g_output_w = w;
    g_output_h = h;
    if (init_swizzle(w, h)) return -1;


    g_gl.glBindFramebuffer(GL_FRAMEBUFFER, g_render_fbo);
    g_gl.glViewport(0, 0, (GLsizei)w, (GLsizei)h);


    static int logged_once = 0;
    if (!logged_once) {
        fprintf(stderr, "glproxy-srv: dmabuf output bound %ux%u stride=%u fourcc=0x%x (swizzle)\n",
                w, h, stride, fourcc);
        logged_once = 1;
    }
    return 0;
}

int glp_present(void)
{

    g_gl.glBindVertexArray(0);


    g_gl.glBindFramebuffer(GL_FRAMEBUFFER, g_fbo);
    g_gl.glViewport(0, 0, (GLsizei)g_output_w, (GLsizei)g_output_h);
    g_gl.glDisable(GL_DEPTH_TEST);
    g_gl.glDisable(GL_BLEND);


    g_gl.glUseProgram(g_use_identity_blit ? g_identity_prog : g_swizzle_prog);
    g_gl.glActiveTexture(GL_TEXTURE0);
    g_gl.glBindTexture(GL_TEXTURE_2D, g_render_tex);
    g_gl.glBindBuffer(GL_ARRAY_BUFFER, g_quad_vbo);
    g_gl.glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
    g_gl.glEnableVertexAttribArray(0);
    g_gl.glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    g_gl.glDisableVertexAttribArray(0);
    g_gl.glBindBuffer(GL_ARRAY_BUFFER, 0);


    g_gl.glFlush();


    g_gl.glBindFramebuffer(GL_FRAMEBUFFER, g_render_fbo);
    g_gl.glViewport(0, 0, (GLsizei)g_output_w, (GLsizei)g_output_h);
    return 0;
}
