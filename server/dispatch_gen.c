
#include "gl_funcs.h"
#include <string.h>
#include <stdlib.h>
#include "glproxy_proto.h"
#include "server.h"


void glp_dispatch(uint16_t opcode, const void *payload, uint32_t len,
                  int fd_in, void *reply, uint32_t reply_cap,
                  uint32_t *reply_len)
{
    (void)len; (void)fd_in; (void)reply_cap;
    *reply_len = 0;
    switch (opcode) {
    case OP_glActiveTexture: {
        struct {
            GLenum texture;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glActiveTexture(a->texture);
        break;
    }
    case OP_glAttachShader: {
        struct {
            GLuint program;
            GLuint shader;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glAttachShader(a->program, a->shader);
        break;
    }
    case OP_glBindFramebuffer: {
        struct {
            GLenum target;
            GLuint framebuffer;
        } __attribute__((packed)) *a = (void *)payload;
        extern GLuint glp_current_render_fbo(void);
        GLuint __fb = a->framebuffer;
        if (__fb == 0) {
            GLuint __out = glp_current_render_fbo();
            if (__out) __fb = __out;
        }
        g_gl.glBindFramebuffer(a->target, __fb);
        if (getenv("GLP_DEBUG_FBO")) {
            GLint after = -1;
            g_gl.glGetIntegerv(GL_FRAMEBUFFER_BINDING, &after);
            GLenum err = g_gl.glGetError();
            fprintf(stderr, "glproxy-srv: BindFramebuffer target=0x%x req=%u remap=%u after=%d err=0x%x\n",
                    a->target, a->framebuffer, __fb, after, err);
        }
        break;
    }
    case OP_glBindRenderbuffer: {
        struct {
            GLenum target;
            GLuint renderbuffer;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBindRenderbuffer(a->target, a->renderbuffer);
        break;
    }
    case OP_glBindTexture: {
        struct {
            GLenum target;
            GLuint texture;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBindTexture(a->target, a->texture);
        break;
    }
    case OP_glBlendColor: {
        struct {
            GLfloat red;
            GLfloat green;
            GLfloat blue;
            GLfloat alpha;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBlendColor(a->red, a->green, a->blue, a->alpha);
        break;
    }
    case OP_glBlendEquation: {
        struct {
            GLenum mode;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBlendEquation(a->mode);
        break;
    }
    case OP_glBlendEquationSeparate: {
        struct {
            GLenum modeRGB;
            GLenum modeAlpha;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBlendEquationSeparate(a->modeRGB, a->modeAlpha);
        break;
    }
    case OP_glBlendFunc: {
        struct {
            GLenum sfactor;
            GLenum dfactor;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBlendFunc(a->sfactor, a->dfactor);
        break;
    }
    case OP_glBlendFuncSeparate: {
        struct {
            GLenum sfactorRGB;
            GLenum dfactorRGB;
            GLenum sfactorAlpha;
            GLenum dfactorAlpha;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBlendFuncSeparate(a->sfactorRGB, a->dfactorRGB, a->sfactorAlpha, a->dfactorAlpha);
        break;
    }
    case OP_glCheckFramebufferStatus: {
        struct {
            GLenum target;
        } __attribute__((packed)) *a = (void *)payload;
        GLenum r = g_gl.glCheckFramebufferStatus(a->target);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glClear: {
        struct {
            GLbitfield mask;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glClear(a->mask);
        break;
    }
    case OP_glClearColor: {
        struct {
            GLfloat red;
            GLfloat green;
            GLfloat blue;
            GLfloat alpha;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glClearColor(a->red, a->green, a->blue, a->alpha);
        break;
    }
    case OP_glClearDepthf: {
        struct {
            GLfloat d;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glClearDepthf(a->d);
        break;
    }
    case OP_glClearStencil: {
        struct {
            GLint s;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glClearStencil(a->s);
        break;
    }
    case OP_glColorMask: {
        struct {
            GLboolean red;
            GLboolean green;
            GLboolean blue;
            GLboolean alpha;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glColorMask(a->red, a->green, a->blue, a->alpha);
        break;
    }
    case OP_glCompileShader: {
        struct {
            GLuint shader;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glCompileShader(a->shader);
        break;
    }
    case OP_glCompressedTexImage2D: {
        glp_log_unimpl("glCompressedTexImage2D");
        break;
    }
    case OP_glCompressedTexSubImage2D: {
        glp_log_unimpl("glCompressedTexSubImage2D");
        break;
    }
    case OP_glCopyTexImage2D: {
        struct {
            GLenum target;
            GLint level;
            GLenum internalformat;
            GLint x;
            GLint y;
            GLsizei width;
            GLsizei height;
            GLint border;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glCopyTexImage2D(a->target, a->level, a->internalformat, a->x, a->y, a->width, a->height, a->border);
        break;
    }
    case OP_glCopyTexSubImage2D: {
        struct {
            GLenum target;
            GLint level;
            GLint xoffset;
            GLint yoffset;
            GLint x;
            GLint y;
            GLsizei width;
            GLsizei height;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glCopyTexSubImage2D(a->target, a->level, a->xoffset, a->yoffset, a->x, a->y, a->width, a->height);
        break;
    }
    case OP_glCreateProgram: {
        struct {
        } __attribute__((packed)) *a = (void *)payload;
        GLuint r = g_gl.glCreateProgram();
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glCreateShader: {
        struct {
            GLenum type;
        } __attribute__((packed)) *a = (void *)payload;
        GLuint r = g_gl.glCreateShader(a->type);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glCullFace: {
        struct {
            GLenum mode;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glCullFace(a->mode);
        break;
    }
    case OP_glDeleteBuffers: {
        GLsizei n = *(const GLsizei *)payload;
        const GLuint *ids = (const GLuint *)((const char *)payload + sizeof(GLsizei));
        g_gl.glDeleteBuffers(n, ids);
        break;
    }
    case OP_glDeleteFramebuffers: {
        GLsizei n = *(const GLsizei *)payload;
        const GLuint *ids = (const GLuint *)((const char *)payload + sizeof(GLsizei));
        g_gl.glDeleteFramebuffers(n, ids);
        break;
    }
    case OP_glDeleteProgram: {
        struct {
            GLuint program;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glDeleteProgram(a->program);
        break;
    }
    case OP_glDeleteRenderbuffers: {
        GLsizei n = *(const GLsizei *)payload;
        const GLuint *ids = (const GLuint *)((const char *)payload + sizeof(GLsizei));
        g_gl.glDeleteRenderbuffers(n, ids);
        break;
    }
    case OP_glDeleteShader: {
        struct {
            GLuint shader;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glDeleteShader(a->shader);
        break;
    }
    case OP_glDeleteTextures: {
        GLsizei n = *(const GLsizei *)payload;
        const GLuint *ids = (const GLuint *)((const char *)payload + sizeof(GLsizei));
        g_gl.glDeleteTextures(n, ids);
        break;
    }
    case OP_glDepthFunc: {
        struct {
            GLenum func;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glDepthFunc(a->func);
        break;
    }
    case OP_glDepthMask: {
        struct {
            GLboolean flag;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glDepthMask(a->flag);
        break;
    }
    case OP_glDepthRangef: {
        struct {
            GLfloat n;
            GLfloat f;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glDepthRangef(a->n, a->f);
        break;
    }
    case OP_glDetachShader: {
        struct {
            GLuint program;
            GLuint shader;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glDetachShader(a->program, a->shader);
        break;
    }
    case OP_glDisable: {
        struct {
            GLenum cap;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glDisable(a->cap);
        break;
    }
    case OP_glEnable: {
        struct {
            GLenum cap;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glEnable(a->cap);
        break;
    }
    case OP_glFinish: {
        struct {
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glFinish();
        break;
    }
    case OP_glFlush: {
        struct {
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glFlush();
        break;
    }
    case OP_glFramebufferRenderbuffer: {
        struct {
            GLenum target;
            GLenum attachment;
            GLenum renderbuffertarget;
            GLuint renderbuffer;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glFramebufferRenderbuffer(a->target, a->attachment, a->renderbuffertarget, a->renderbuffer);
        break;
    }
    case OP_glFramebufferTexture2D: {
        struct {
            GLenum target;
            GLenum attachment;
            GLenum textarget;
            GLuint texture;
            GLint level;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glFramebufferTexture2D(a->target, a->attachment, a->textarget, a->texture, a->level);
        break;
    }
    case OP_glFrontFace: {
        struct {
            GLenum mode;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glFrontFace(a->mode);
        break;
    }
    case OP_glGenBuffers: {
        GLsizei n = *(const GLsizei *)payload;
        GLuint *out = (GLuint *)reply;
        g_gl.glGenBuffers(n, out);
        *reply_len = n * sizeof(GLuint);
        break;
    }
    case OP_glGenerateMipmap: {
        struct {
            GLenum target;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glGenerateMipmap(a->target);
        break;
    }
    case OP_glGenFramebuffers: {
        GLsizei n = *(const GLsizei *)payload;
        GLuint *out = (GLuint *)reply;
        g_gl.glGenFramebuffers(n, out);
        *reply_len = n * sizeof(GLuint);
        break;
    }
    case OP_glGenRenderbuffers: {
        GLsizei n = *(const GLsizei *)payload;
        GLuint *out = (GLuint *)reply;
        g_gl.glGenRenderbuffers(n, out);
        *reply_len = n * sizeof(GLuint);
        break;
    }
    case OP_glGenTextures: {
        GLsizei n = *(const GLsizei *)payload;
        GLuint *out = (GLuint *)reply;
        g_gl.glGenTextures(n, out);
        *reply_len = n * sizeof(GLuint);
        break;
    }
    case OP_glGetActiveAttrib: {
        glp_log_unimpl("glGetActiveAttrib");
        break;
    }
    case OP_glGetActiveUniform: {
        glp_log_unimpl("glGetActiveUniform");
        break;
    }
    case OP_glGetAttachedShaders: {
        glp_log_unimpl("glGetAttachedShaders");
        break;
    }
    case OP_glGetBufferParameteriv: {
        glp_log_unimpl("glGetBufferParameteriv");
        break;
    }
    case OP_glGetError: {
        struct {
        } __attribute__((packed)) *a = (void *)payload;
        GLenum r = g_gl.glGetError();
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glGetFramebufferAttachmentParameteriv: {
        struct {
            GLenum target;
            GLenum attachment;
            GLenum pname;
        } __attribute__((packed)) *a = (void *)payload;
        GLint v = 0;
        g_gl.glGetFramebufferAttachmentParameteriv(a->target, a->attachment, a->pname, &v);
        memcpy(reply, &v, sizeof(v));
        *reply_len = sizeof(v);
        break;
    }
    case OP_glGetProgramiv: {
        struct {
            GLuint program;
            GLenum pname;
        } __attribute__((packed)) *a = (void *)payload;
        GLint v = 0;
        g_gl.glGetProgramiv(a->program, a->pname, &v);
        memcpy(reply, &v, sizeof(v));
        *reply_len = sizeof(v);
        break;
    }
    case OP_glGetRenderbufferParameteriv: {
        struct {
            GLenum target;
            GLenum pname;
        } __attribute__((packed)) *a = (void *)payload;
        GLint v = 0;
        g_gl.glGetRenderbufferParameteriv(a->target, a->pname, &v);
        memcpy(reply, &v, sizeof(v));
        *reply_len = sizeof(v);
        break;
    }
    case OP_glGetShaderiv: {
        struct {
            GLuint shader;
            GLenum pname;
        } __attribute__((packed)) *a = (void *)payload;
        GLint v = 0;
        g_gl.glGetShaderiv(a->shader, a->pname, &v);
        memcpy(reply, &v, sizeof(v));
        *reply_len = sizeof(v);
        break;
    }
    case OP_glGetShaderPrecisionFormat: {
        glp_log_unimpl("glGetShaderPrecisionFormat");
        break;
    }
    case OP_glGetShaderSource: {
        glp_log_unimpl("glGetShaderSource");
        break;
    }
    case OP_glGetTexParameterfv: {
        glp_log_unimpl("glGetTexParameterfv");
        break;
    }
    case OP_glGetTexParameteriv: {
        glp_log_unimpl("glGetTexParameteriv");
        break;
    }
    case OP_glGetUniformfv: {
        glp_log_unimpl("glGetUniformfv");
        break;
    }
    case OP_glGetUniformiv: {
        glp_log_unimpl("glGetUniformiv");
        break;
    }
    case OP_glGetVertexAttribfv: {
        glp_log_unimpl("glGetVertexAttribfv");
        break;
    }
    case OP_glGetVertexAttribiv: {
        glp_log_unimpl("glGetVertexAttribiv");
        break;
    }
    case OP_glGetVertexAttribPointerv: {
        glp_log_unimpl("glGetVertexAttribPointerv");
        break;
    }
    case OP_glHint: {
        struct {
            GLenum target;
            GLenum mode;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glHint(a->target, a->mode);
        break;
    }
    case OP_glIsBuffer: {
        struct {
            GLuint buffer;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsBuffer(a->buffer);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glIsEnabled: {
        struct {
            GLenum cap;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsEnabled(a->cap);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glIsFramebuffer: {
        struct {
            GLuint framebuffer;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsFramebuffer(a->framebuffer);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glIsProgram: {
        struct {
            GLuint program;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsProgram(a->program);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glIsRenderbuffer: {
        struct {
            GLuint renderbuffer;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsRenderbuffer(a->renderbuffer);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glIsShader: {
        struct {
            GLuint shader;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsShader(a->shader);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glIsTexture: {
        struct {
            GLuint texture;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsTexture(a->texture);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glLineWidth: {
        struct {
            GLfloat width;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glLineWidth(a->width);
        break;
    }
    case OP_glLinkProgram: {
        struct {
            GLuint program;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glLinkProgram(a->program);
        break;
    }
    case OP_glPixelStorei: {
        struct {
            GLenum pname;
            GLint param;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glPixelStorei(a->pname, a->param);
        break;
    }
    case OP_glPolygonOffset: {
        struct {
            GLfloat factor;
            GLfloat units;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glPolygonOffset(a->factor, a->units);
        break;
    }
    case OP_glReleaseShaderCompiler: {
        struct {
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glReleaseShaderCompiler();
        break;
    }
    case OP_glRenderbufferStorage: {
        struct {
            GLenum target;
            GLenum internalformat;
            GLsizei width;
            GLsizei height;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glRenderbufferStorage(a->target, a->internalformat, a->width, a->height);
        break;
    }
    case OP_glSampleCoverage: {
        struct {
            GLfloat value;
            GLboolean invert;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glSampleCoverage(a->value, a->invert);
        break;
    }
    case OP_glScissor: {
        struct {
            GLint x;
            GLint y;
            GLsizei width;
            GLsizei height;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glScissor(a->x, a->y, a->width, a->height);
        break;
    }
    case OP_glShaderBinary: {
        glp_log_unimpl("glShaderBinary");
        break;
    }
    case OP_glStencilFunc: {
        struct {
            GLenum func;
            GLint ref;
            GLuint mask;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glStencilFunc(a->func, a->ref, a->mask);
        break;
    }
    case OP_glStencilFuncSeparate: {
        struct {
            GLenum face;
            GLenum func;
            GLint ref;
            GLuint mask;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glStencilFuncSeparate(a->face, a->func, a->ref, a->mask);
        break;
    }
    case OP_glStencilMask: {
        struct {
            GLuint mask;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glStencilMask(a->mask);
        break;
    }
    case OP_glStencilMaskSeparate: {
        struct {
            GLenum face;
            GLuint mask;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glStencilMaskSeparate(a->face, a->mask);
        break;
    }
    case OP_glStencilOp: {
        struct {
            GLenum fail;
            GLenum zfail;
            GLenum zpass;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glStencilOp(a->fail, a->zfail, a->zpass);
        break;
    }
    case OP_glStencilOpSeparate: {
        struct {
            GLenum face;
            GLenum sfail;
            GLenum dpfail;
            GLenum dppass;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glStencilOpSeparate(a->face, a->sfail, a->dpfail, a->dppass);
        break;
    }
    case OP_glTexParameterf: {
        struct {
            GLenum target;
            GLenum pname;
            GLfloat param;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glTexParameterf(a->target, a->pname, a->param);
        break;
    }
    case OP_glTexParameterfv: {
        glp_log_unimpl("glTexParameterfv");
        break;
    }
    case OP_glTexParameteri: {
        struct {
            GLenum target;
            GLenum pname;
            GLint param;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glTexParameteri(a->target, a->pname, a->param);
        break;
    }
    case OP_glTexParameteriv: {
        glp_log_unimpl("glTexParameteriv");
        break;
    }
    case OP_glUniform1f: {
        struct {
            GLint location;
            GLfloat v0;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform1f(a->location, a->v0);
        break;
    }
    case OP_glUniform1i: {
        struct {
            GLint location;
            GLint v0;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform1i(a->location, a->v0);
        break;
    }
    case OP_glUniform2f: {
        struct {
            GLint location;
            GLfloat v0;
            GLfloat v1;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform2f(a->location, a->v0, a->v1);
        break;
    }
    case OP_glUniform2i: {
        struct {
            GLint location;
            GLint v0;
            GLint v1;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform2i(a->location, a->v0, a->v1);
        break;
    }
    case OP_glUniform3f: {
        struct {
            GLint location;
            GLfloat v0;
            GLfloat v1;
            GLfloat v2;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform3f(a->location, a->v0, a->v1, a->v2);
        break;
    }
    case OP_glUniform3i: {
        struct {
            GLint location;
            GLint v0;
            GLint v1;
            GLint v2;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform3i(a->location, a->v0, a->v1, a->v2);
        break;
    }
    case OP_glUniform4f: {
        struct {
            GLint location;
            GLfloat v0;
            GLfloat v1;
            GLfloat v2;
            GLfloat v3;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform4f(a->location, a->v0, a->v1, a->v2, a->v3);
        break;
    }
    case OP_glUniform4i: {
        struct {
            GLint location;
            GLint v0;
            GLint v1;
            GLint v2;
            GLint v3;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform4i(a->location, a->v0, a->v1, a->v2, a->v3);
        break;
    }
    case OP_glUseProgram: {
        struct {
            GLuint program;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUseProgram(a->program);
        break;
    }
    case OP_glValidateProgram: {
        struct {
            GLuint program;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glValidateProgram(a->program);
        break;
    }
    case OP_glVertexAttrib1f: {
        struct {
            GLuint index;
            GLfloat x;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glVertexAttrib1f(a->index, a->x);
        break;
    }
    case OP_glVertexAttrib1fv: {
        glp_log_unimpl("glVertexAttrib1fv");
        break;
    }
    case OP_glVertexAttrib2f: {
        struct {
            GLuint index;
            GLfloat x;
            GLfloat y;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glVertexAttrib2f(a->index, a->x, a->y);
        break;
    }
    case OP_glVertexAttrib2fv: {
        glp_log_unimpl("glVertexAttrib2fv");
        break;
    }
    case OP_glVertexAttrib3f: {
        struct {
            GLuint index;
            GLfloat x;
            GLfloat y;
            GLfloat z;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glVertexAttrib3f(a->index, a->x, a->y, a->z);
        break;
    }
    case OP_glVertexAttrib3fv: {
        glp_log_unimpl("glVertexAttrib3fv");
        break;
    }
    case OP_glVertexAttrib4f: {
        struct {
            GLuint index;
            GLfloat x;
            GLfloat y;
            GLfloat z;
            GLfloat w;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glVertexAttrib4f(a->index, a->x, a->y, a->z, a->w);
        break;
    }
    case OP_glVertexAttrib4fv: {
        glp_log_unimpl("glVertexAttrib4fv");
        break;
    }
    case OP_glViewport: {
        struct {
            GLint x;
            GLint y;
            GLsizei width;
            GLsizei height;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glViewport(a->x, a->y, a->width, a->height);
        break;
    }
    case OP_glReadBuffer: {
        struct {
            GLenum src;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glReadBuffer(a->src);
        break;
    }
    case OP_glDrawRangeElements: {
        glp_log_unimpl("glDrawRangeElements");
        break;
    }
    case OP_glTexImage3D: {
        glp_log_unimpl("glTexImage3D");
        break;
    }
    case OP_glTexSubImage3D: {
        glp_log_unimpl("glTexSubImage3D");
        break;
    }
    case OP_glCopyTexSubImage3D: {
        struct {
            GLenum target;
            GLint level;
            GLint xoffset;
            GLint yoffset;
            GLint zoffset;
            GLint x;
            GLint y;
            GLsizei width;
            GLsizei height;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glCopyTexSubImage3D(a->target, a->level, a->xoffset, a->yoffset, a->zoffset, a->x, a->y, a->width, a->height);
        break;
    }
    case OP_glCompressedTexImage3D: {
        glp_log_unimpl("glCompressedTexImage3D");
        break;
    }
    case OP_glCompressedTexSubImage3D: {
        glp_log_unimpl("glCompressedTexSubImage3D");
        break;
    }
    case OP_glGenQueries: {
        GLsizei n = *(const GLsizei *)payload;
        GLuint *out = (GLuint *)reply;
        g_gl.glGenQueries(n, out);
        *reply_len = n * sizeof(GLuint);
        break;
    }
    case OP_glDeleteQueries: {
        GLsizei n = *(const GLsizei *)payload;
        const GLuint *ids = (const GLuint *)((const char *)payload + sizeof(GLsizei));
        g_gl.glDeleteQueries(n, ids);
        break;
    }
    case OP_glIsQuery: {
        struct {
            GLuint id;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsQuery(a->id);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glBeginQuery: {
        struct {
            GLenum target;
            GLuint id;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBeginQuery(a->target, a->id);
        break;
    }
    case OP_glEndQuery: {
        struct {
            GLenum target;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glEndQuery(a->target);
        break;
    }
    case OP_glGetQueryiv: {
        glp_log_unimpl("glGetQueryiv");
        break;
    }
    case OP_glGetQueryObjectuiv: {
        glp_log_unimpl("glGetQueryObjectuiv");
        break;
    }
    case OP_glGetBufferPointerv: {
        glp_log_unimpl("glGetBufferPointerv");
        break;
    }
    case OP_glUniformMatrix2x3fv: {
        glp_log_unimpl("glUniformMatrix2x3fv");
        break;
    }
    case OP_glUniformMatrix3x2fv: {
        glp_log_unimpl("glUniformMatrix3x2fv");
        break;
    }
    case OP_glUniformMatrix2x4fv: {
        glp_log_unimpl("glUniformMatrix2x4fv");
        break;
    }
    case OP_glUniformMatrix4x2fv: {
        glp_log_unimpl("glUniformMatrix4x2fv");
        break;
    }
    case OP_glUniformMatrix3x4fv: {
        glp_log_unimpl("glUniformMatrix3x4fv");
        break;
    }
    case OP_glUniformMatrix4x3fv: {
        glp_log_unimpl("glUniformMatrix4x3fv");
        break;
    }
    case OP_glBlitFramebuffer: {
        struct {
            GLint srcX0;
            GLint srcY0;
            GLint srcX1;
            GLint srcY1;
            GLint dstX0;
            GLint dstY0;
            GLint dstX1;
            GLint dstY1;
            GLbitfield mask;
            GLenum filter;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBlitFramebuffer(a->srcX0, a->srcY0, a->srcX1, a->srcY1, a->dstX0, a->dstY0, a->dstX1, a->dstY1, a->mask, a->filter);
        break;
    }
    case OP_glRenderbufferStorageMultisample: {
        struct {
            GLenum target;
            GLsizei samples;
            GLenum internalformat;
            GLsizei width;
            GLsizei height;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glRenderbufferStorageMultisample(a->target, a->samples, a->internalformat, a->width, a->height);
        break;
    }
    case OP_glFramebufferTextureLayer: {
        struct {
            GLenum target;
            GLenum attachment;
            GLuint texture;
            GLint level;
            GLint layer;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glFramebufferTextureLayer(a->target, a->attachment, a->texture, a->level, a->layer);
        break;
    }
    case OP_glFlushMappedBufferRange: {
        struct {
            GLenum target;
            GLintptr offset;
            GLsizeiptr length;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glFlushMappedBufferRange(a->target, a->offset, a->length);
        break;
    }
    case OP_glBindVertexArray: {
        struct {
            GLuint array;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBindVertexArray(a->array);
        break;
    }
    case OP_glDeleteVertexArrays: {
        GLsizei n = *(const GLsizei *)payload;
        const GLuint *ids = (const GLuint *)((const char *)payload + sizeof(GLsizei));
        g_gl.glDeleteVertexArrays(n, ids);
        break;
    }
    case OP_glGenVertexArrays: {
        GLsizei n = *(const GLsizei *)payload;
        GLuint *out = (GLuint *)reply;
        g_gl.glGenVertexArrays(n, out);
        *reply_len = n * sizeof(GLuint);
        break;
    }
    case OP_glIsVertexArray: {
        struct {
            GLuint array;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsVertexArray(a->array);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glGetIntegeri_v: {
        glp_log_unimpl("glGetIntegeri_v");
        break;
    }
    case OP_glBeginTransformFeedback: {
        struct {
            GLenum primitiveMode;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBeginTransformFeedback(a->primitiveMode);
        break;
    }
    case OP_glEndTransformFeedback: {
        struct {
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glEndTransformFeedback();
        break;
    }
    case OP_glBindBufferRange: {
        struct {
            GLenum target;
            GLuint index;
            GLuint buffer;
            GLintptr offset;
            GLsizeiptr size;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBindBufferRange(a->target, a->index, a->buffer, a->offset, a->size);
        break;
    }
    case OP_glBindBufferBase: {
        struct {
            GLenum target;
            GLuint index;
            GLuint buffer;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBindBufferBase(a->target, a->index, a->buffer);
        break;
    }
    case OP_glTransformFeedbackVaryings: {
        glp_log_unimpl("glTransformFeedbackVaryings");
        break;
    }
    case OP_glGetTransformFeedbackVarying: {
        glp_log_unimpl("glGetTransformFeedbackVarying");
        break;
    }
    case OP_glVertexAttribIPointer: {
        glp_log_unimpl("glVertexAttribIPointer");
        break;
    }
    case OP_glGetVertexAttribIiv: {
        glp_log_unimpl("glGetVertexAttribIiv");
        break;
    }
    case OP_glGetVertexAttribIuiv: {
        glp_log_unimpl("glGetVertexAttribIuiv");
        break;
    }
    case OP_glVertexAttribI4i: {
        struct {
            GLuint index;
            GLint x;
            GLint y;
            GLint z;
            GLint w;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glVertexAttribI4i(a->index, a->x, a->y, a->z, a->w);
        break;
    }
    case OP_glVertexAttribI4ui: {
        struct {
            GLuint index;
            GLuint x;
            GLuint y;
            GLuint z;
            GLuint w;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glVertexAttribI4ui(a->index, a->x, a->y, a->z, a->w);
        break;
    }
    case OP_glVertexAttribI4iv: {
        glp_log_unimpl("glVertexAttribI4iv");
        break;
    }
    case OP_glVertexAttribI4uiv: {
        glp_log_unimpl("glVertexAttribI4uiv");
        break;
    }
    case OP_glGetUniformuiv: {
        glp_log_unimpl("glGetUniformuiv");
        break;
    }
    case OP_glGetFragDataLocation: {
        glp_log_unimpl("glGetFragDataLocation");
        break;
    }
    case OP_glUniform1ui: {
        struct {
            GLint location;
            GLuint v0;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform1ui(a->location, a->v0);
        break;
    }
    case OP_glUniform2ui: {
        struct {
            GLint location;
            GLuint v0;
            GLuint v1;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform2ui(a->location, a->v0, a->v1);
        break;
    }
    case OP_glUniform3ui: {
        struct {
            GLint location;
            GLuint v0;
            GLuint v1;
            GLuint v2;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform3ui(a->location, a->v0, a->v1, a->v2);
        break;
    }
    case OP_glUniform4ui: {
        struct {
            GLint location;
            GLuint v0;
            GLuint v1;
            GLuint v2;
            GLuint v3;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniform4ui(a->location, a->v0, a->v1, a->v2, a->v3);
        break;
    }
    case OP_glUniform1uiv: {
        glp_log_unimpl("glUniform1uiv");
        break;
    }
    case OP_glUniform2uiv: {
        glp_log_unimpl("glUniform2uiv");
        break;
    }
    case OP_glUniform3uiv: {
        glp_log_unimpl("glUniform3uiv");
        break;
    }
    case OP_glUniform4uiv: {
        glp_log_unimpl("glUniform4uiv");
        break;
    }
    case OP_glClearBufferiv: {
        glp_log_unimpl("glClearBufferiv");
        break;
    }
    case OP_glClearBufferuiv: {
        glp_log_unimpl("glClearBufferuiv");
        break;
    }
    case OP_glClearBufferfv: {
        glp_log_unimpl("glClearBufferfv");
        break;
    }
    case OP_glClearBufferfi: {
        struct {
            GLenum buffer;
            GLint drawbuffer;
            GLfloat depth;
            GLint stencil;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glClearBufferfi(a->buffer, a->drawbuffer, a->depth, a->stencil);
        break;
    }
    case OP_glCopyBufferSubData: {
        struct {
            GLenum readTarget;
            GLenum writeTarget;
            GLintptr readOffset;
            GLintptr writeOffset;
            GLsizeiptr size;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glCopyBufferSubData(a->readTarget, a->writeTarget, a->readOffset, a->writeOffset, a->size);
        break;
    }
    case OP_glGetUniformIndices: {
        glp_log_unimpl("glGetUniformIndices");
        break;
    }
    case OP_glGetActiveUniformsiv: {
        glp_log_unimpl("glGetActiveUniformsiv");
        break;
    }
    case OP_glGetUniformBlockIndex: {
        glp_log_unimpl("glGetUniformBlockIndex");
        break;
    }
    case OP_glGetActiveUniformBlockiv: {
        glp_log_unimpl("glGetActiveUniformBlockiv");
        break;
    }
    case OP_glGetActiveUniformBlockName: {
        glp_log_unimpl("glGetActiveUniformBlockName");
        break;
    }
    case OP_glUniformBlockBinding: {
        struct {
            GLuint program;
            GLuint uniformBlockIndex;
            GLuint uniformBlockBinding;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUniformBlockBinding(a->program, a->uniformBlockIndex, a->uniformBlockBinding);
        break;
    }
    case OP_glDrawArraysInstanced: {
        struct {
            GLenum mode;
            GLint first;
            GLsizei count;
            GLsizei instancecount;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glDrawArraysInstanced(a->mode, a->first, a->count, a->instancecount);
        break;
    }
    case OP_glDrawElementsInstanced: {
        glp_log_unimpl("glDrawElementsInstanced");
        break;
    }
    case OP_glGetInteger64v: {
        glp_log_unimpl("glGetInteger64v");
        break;
    }
    case OP_glGetSynciv: {
        glp_log_unimpl("glGetSynciv");
        break;
    }
    case OP_glGetInteger64i_v: {
        glp_log_unimpl("glGetInteger64i_v");
        break;
    }
    case OP_glGetBufferParameteri64v: {
        glp_log_unimpl("glGetBufferParameteri64v");
        break;
    }
    case OP_glGenSamplers: {
        GLsizei n = *(const GLsizei *)payload;
        GLuint *out = (GLuint *)reply;
        g_gl.glGenSamplers(n, out);
        *reply_len = n * sizeof(GLuint);
        break;
    }
    case OP_glDeleteSamplers: {
        GLsizei n = *(const GLsizei *)payload;
        const GLuint *ids = (const GLuint *)((const char *)payload + sizeof(GLsizei));
        g_gl.glDeleteSamplers(n, ids);
        break;
    }
    case OP_glIsSampler: {
        struct {
            GLuint sampler;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsSampler(a->sampler);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glBindSampler: {
        struct {
            GLuint unit;
            GLuint sampler;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBindSampler(a->unit, a->sampler);
        break;
    }
    case OP_glSamplerParameteri: {
        struct {
            GLuint sampler;
            GLenum pname;
            GLint param;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glSamplerParameteri(a->sampler, a->pname, a->param);
        break;
    }
    case OP_glSamplerParameteriv: {
        glp_log_unimpl("glSamplerParameteriv");
        break;
    }
    case OP_glSamplerParameterf: {
        struct {
            GLuint sampler;
            GLenum pname;
            GLfloat param;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glSamplerParameterf(a->sampler, a->pname, a->param);
        break;
    }
    case OP_glSamplerParameterfv: {
        glp_log_unimpl("glSamplerParameterfv");
        break;
    }
    case OP_glGetSamplerParameteriv: {
        glp_log_unimpl("glGetSamplerParameteriv");
        break;
    }
    case OP_glGetSamplerParameterfv: {
        glp_log_unimpl("glGetSamplerParameterfv");
        break;
    }
    case OP_glVertexAttribDivisor: {
        struct {
            GLuint index;
            GLuint divisor;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glVertexAttribDivisor(a->index, a->divisor);
        break;
    }
    case OP_glBindTransformFeedback: {
        struct {
            GLenum target;
            GLuint id;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBindTransformFeedback(a->target, a->id);
        break;
    }
    case OP_glDeleteTransformFeedbacks: {
        GLsizei n = *(const GLsizei *)payload;
        const GLuint *ids = (const GLuint *)((const char *)payload + sizeof(GLsizei));
        g_gl.glDeleteTransformFeedbacks(n, ids);
        break;
    }
    case OP_glGenTransformFeedbacks: {
        GLsizei n = *(const GLsizei *)payload;
        GLuint *out = (GLuint *)reply;
        g_gl.glGenTransformFeedbacks(n, out);
        *reply_len = n * sizeof(GLuint);
        break;
    }
    case OP_glIsTransformFeedback: {
        struct {
            GLuint id;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsTransformFeedback(a->id);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glPauseTransformFeedback: {
        struct {
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glPauseTransformFeedback();
        break;
    }
    case OP_glResumeTransformFeedback: {
        struct {
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glResumeTransformFeedback();
        break;
    }
    case OP_glGetProgramBinary: {
        glp_log_unimpl("glGetProgramBinary");
        break;
    }
    case OP_glProgramBinary: {
        glp_log_unimpl("glProgramBinary");
        break;
    }
    case OP_glProgramParameteri: {
        struct {
            GLuint program;
            GLenum pname;
            GLint value;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramParameteri(a->program, a->pname, a->value);
        break;
    }
    case OP_glInvalidateFramebuffer: {
        glp_log_unimpl("glInvalidateFramebuffer");
        break;
    }
    case OP_glInvalidateSubFramebuffer: {
        glp_log_unimpl("glInvalidateSubFramebuffer");
        break;
    }
    case OP_glTexStorage2D: {
        struct {
            GLenum target;
            GLsizei levels;
            GLenum internalformat;
            GLsizei width;
            GLsizei height;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glTexStorage2D(a->target, a->levels, a->internalformat, a->width, a->height);
        break;
    }
    case OP_glTexStorage3D: {
        struct {
            GLenum target;
            GLsizei levels;
            GLenum internalformat;
            GLsizei width;
            GLsizei height;
            GLsizei depth;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glTexStorage3D(a->target, a->levels, a->internalformat, a->width, a->height, a->depth);
        break;
    }
    case OP_glGetInternalformativ: {
        glp_log_unimpl("glGetInternalformativ");
        break;
    }
    case OP_glDispatchCompute: {
        struct {
            GLuint num_groups_x;
            GLuint num_groups_y;
            GLuint num_groups_z;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glDispatchCompute(a->num_groups_x, a->num_groups_y, a->num_groups_z);
        break;
    }
    case OP_glDispatchComputeIndirect: {
        struct {
            GLintptr indirect;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glDispatchComputeIndirect(a->indirect);
        break;
    }
    case OP_glDrawArraysIndirect: {
        glp_log_unimpl("glDrawArraysIndirect");
        break;
    }
    case OP_glDrawElementsIndirect: {
        glp_log_unimpl("glDrawElementsIndirect");
        break;
    }
    case OP_glFramebufferParameteri: {
        struct {
            GLenum target;
            GLenum pname;
            GLint param;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glFramebufferParameteri(a->target, a->pname, a->param);
        break;
    }
    case OP_glGetFramebufferParameteriv: {
        glp_log_unimpl("glGetFramebufferParameteriv");
        break;
    }
    case OP_glGetProgramInterfaceiv: {
        glp_log_unimpl("glGetProgramInterfaceiv");
        break;
    }
    case OP_glGetProgramResourceIndex: {
        glp_log_unimpl("glGetProgramResourceIndex");
        break;
    }
    case OP_glGetProgramResourceName: {
        glp_log_unimpl("glGetProgramResourceName");
        break;
    }
    case OP_glGetProgramResourceiv: {
        glp_log_unimpl("glGetProgramResourceiv");
        break;
    }
    case OP_glGetProgramResourceLocation: {
        glp_log_unimpl("glGetProgramResourceLocation");
        break;
    }
    case OP_glUseProgramStages: {
        struct {
            GLuint pipeline;
            GLbitfield stages;
            GLuint program;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glUseProgramStages(a->pipeline, a->stages, a->program);
        break;
    }
    case OP_glActiveShaderProgram: {
        struct {
            GLuint pipeline;
            GLuint program;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glActiveShaderProgram(a->pipeline, a->program);
        break;
    }
    case OP_glCreateShaderProgramv: {
        glp_log_unimpl("glCreateShaderProgramv");
        break;
    }
    case OP_glBindProgramPipeline: {
        struct {
            GLuint pipeline;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBindProgramPipeline(a->pipeline);
        break;
    }
    case OP_glDeleteProgramPipelines: {
        GLsizei n = *(const GLsizei *)payload;
        const GLuint *ids = (const GLuint *)((const char *)payload + sizeof(GLsizei));
        g_gl.glDeleteProgramPipelines(n, ids);
        break;
    }
    case OP_glGenProgramPipelines: {
        GLsizei n = *(const GLsizei *)payload;
        GLuint *out = (GLuint *)reply;
        g_gl.glGenProgramPipelines(n, out);
        *reply_len = n * sizeof(GLuint);
        break;
    }
    case OP_glIsProgramPipeline: {
        struct {
            GLuint pipeline;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsProgramPipeline(a->pipeline);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glGetProgramPipelineiv: {
        glp_log_unimpl("glGetProgramPipelineiv");
        break;
    }
    case OP_glProgramUniform1i: {
        struct {
            GLuint program;
            GLint location;
            GLint v0;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform1i(a->program, a->location, a->v0);
        break;
    }
    case OP_glProgramUniform2i: {
        struct {
            GLuint program;
            GLint location;
            GLint v0;
            GLint v1;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform2i(a->program, a->location, a->v0, a->v1);
        break;
    }
    case OP_glProgramUniform3i: {
        struct {
            GLuint program;
            GLint location;
            GLint v0;
            GLint v1;
            GLint v2;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform3i(a->program, a->location, a->v0, a->v1, a->v2);
        break;
    }
    case OP_glProgramUniform4i: {
        struct {
            GLuint program;
            GLint location;
            GLint v0;
            GLint v1;
            GLint v2;
            GLint v3;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform4i(a->program, a->location, a->v0, a->v1, a->v2, a->v3);
        break;
    }
    case OP_glProgramUniform1ui: {
        struct {
            GLuint program;
            GLint location;
            GLuint v0;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform1ui(a->program, a->location, a->v0);
        break;
    }
    case OP_glProgramUniform2ui: {
        struct {
            GLuint program;
            GLint location;
            GLuint v0;
            GLuint v1;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform2ui(a->program, a->location, a->v0, a->v1);
        break;
    }
    case OP_glProgramUniform3ui: {
        struct {
            GLuint program;
            GLint location;
            GLuint v0;
            GLuint v1;
            GLuint v2;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform3ui(a->program, a->location, a->v0, a->v1, a->v2);
        break;
    }
    case OP_glProgramUniform4ui: {
        struct {
            GLuint program;
            GLint location;
            GLuint v0;
            GLuint v1;
            GLuint v2;
            GLuint v3;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform4ui(a->program, a->location, a->v0, a->v1, a->v2, a->v3);
        break;
    }
    case OP_glProgramUniform1f: {
        struct {
            GLuint program;
            GLint location;
            GLfloat v0;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform1f(a->program, a->location, a->v0);
        break;
    }
    case OP_glProgramUniform2f: {
        struct {
            GLuint program;
            GLint location;
            GLfloat v0;
            GLfloat v1;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform2f(a->program, a->location, a->v0, a->v1);
        break;
    }
    case OP_glProgramUniform3f: {
        struct {
            GLuint program;
            GLint location;
            GLfloat v0;
            GLfloat v1;
            GLfloat v2;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform3f(a->program, a->location, a->v0, a->v1, a->v2);
        break;
    }
    case OP_glProgramUniform4f: {
        struct {
            GLuint program;
            GLint location;
            GLfloat v0;
            GLfloat v1;
            GLfloat v2;
            GLfloat v3;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glProgramUniform4f(a->program, a->location, a->v0, a->v1, a->v2, a->v3);
        break;
    }
    case OP_glProgramUniform1iv: {
        glp_log_unimpl("glProgramUniform1iv");
        break;
    }
    case OP_glProgramUniform2iv: {
        glp_log_unimpl("glProgramUniform2iv");
        break;
    }
    case OP_glProgramUniform3iv: {
        glp_log_unimpl("glProgramUniform3iv");
        break;
    }
    case OP_glProgramUniform4iv: {
        glp_log_unimpl("glProgramUniform4iv");
        break;
    }
    case OP_glProgramUniform1uiv: {
        glp_log_unimpl("glProgramUniform1uiv");
        break;
    }
    case OP_glProgramUniform2uiv: {
        glp_log_unimpl("glProgramUniform2uiv");
        break;
    }
    case OP_glProgramUniform3uiv: {
        glp_log_unimpl("glProgramUniform3uiv");
        break;
    }
    case OP_glProgramUniform4uiv: {
        glp_log_unimpl("glProgramUniform4uiv");
        break;
    }
    case OP_glProgramUniform1fv: {
        glp_log_unimpl("glProgramUniform1fv");
        break;
    }
    case OP_glProgramUniform2fv: {
        glp_log_unimpl("glProgramUniform2fv");
        break;
    }
    case OP_glProgramUniform3fv: {
        glp_log_unimpl("glProgramUniform3fv");
        break;
    }
    case OP_glProgramUniform4fv: {
        glp_log_unimpl("glProgramUniform4fv");
        break;
    }
    case OP_glProgramUniformMatrix2fv: {
        glp_log_unimpl("glProgramUniformMatrix2fv");
        break;
    }
    case OP_glProgramUniformMatrix3fv: {
        glp_log_unimpl("glProgramUniformMatrix3fv");
        break;
    }
    case OP_glProgramUniformMatrix4fv: {
        glp_log_unimpl("glProgramUniformMatrix4fv");
        break;
    }
    case OP_glProgramUniformMatrix2x3fv: {
        glp_log_unimpl("glProgramUniformMatrix2x3fv");
        break;
    }
    case OP_glProgramUniformMatrix3x2fv: {
        glp_log_unimpl("glProgramUniformMatrix3x2fv");
        break;
    }
    case OP_glProgramUniformMatrix2x4fv: {
        glp_log_unimpl("glProgramUniformMatrix2x4fv");
        break;
    }
    case OP_glProgramUniformMatrix4x2fv: {
        glp_log_unimpl("glProgramUniformMatrix4x2fv");
        break;
    }
    case OP_glProgramUniformMatrix3x4fv: {
        glp_log_unimpl("glProgramUniformMatrix3x4fv");
        break;
    }
    case OP_glProgramUniformMatrix4x3fv: {
        glp_log_unimpl("glProgramUniformMatrix4x3fv");
        break;
    }
    case OP_glValidateProgramPipeline: {
        struct {
            GLuint pipeline;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glValidateProgramPipeline(a->pipeline);
        break;
    }
    case OP_glGetProgramPipelineInfoLog: {
        glp_log_unimpl("glGetProgramPipelineInfoLog");
        break;
    }
    case OP_glBindImageTexture: {
        struct {
            GLuint unit;
            GLuint texture;
            GLint level;
            GLboolean layered;
            GLint layer;
            GLenum access;
            GLenum format;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBindImageTexture(a->unit, a->texture, a->level, a->layered, a->layer, a->access, a->format);
        break;
    }
    case OP_glGetBooleani_v: {
        glp_log_unimpl("glGetBooleani_v");
        break;
    }
    case OP_glMemoryBarrier: {
        struct {
            GLbitfield barriers;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glMemoryBarrier(a->barriers);
        break;
    }
    case OP_glMemoryBarrierByRegion: {
        struct {
            GLbitfield barriers;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glMemoryBarrierByRegion(a->barriers);
        break;
    }
    case OP_glTexStorage2DMultisample: {
        struct {
            GLenum target;
            GLsizei samples;
            GLenum internalformat;
            GLsizei width;
            GLsizei height;
            GLboolean fixedsamplelocations;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glTexStorage2DMultisample(a->target, a->samples, a->internalformat, a->width, a->height, a->fixedsamplelocations);
        break;
    }
    case OP_glGetMultisamplefv: {
        glp_log_unimpl("glGetMultisamplefv");
        break;
    }
    case OP_glSampleMaski: {
        struct {
            GLuint maskNumber;
            GLbitfield mask;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glSampleMaski(a->maskNumber, a->mask);
        break;
    }
    case OP_glGetTexLevelParameteriv: {
        glp_log_unimpl("glGetTexLevelParameteriv");
        break;
    }
    case OP_glGetTexLevelParameterfv: {
        glp_log_unimpl("glGetTexLevelParameterfv");
        break;
    }
    case OP_glBindVertexBuffer: {
        struct {
            GLuint bindingindex;
            GLuint buffer;
            GLintptr offset;
            GLsizei stride;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBindVertexBuffer(a->bindingindex, a->buffer, a->offset, a->stride);
        break;
    }
    case OP_glVertexAttribFormat: {
        struct {
            GLuint attribindex;
            GLint size;
            GLenum type;
            GLboolean normalized;
            GLuint relativeoffset;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glVertexAttribFormat(a->attribindex, a->size, a->type, a->normalized, a->relativeoffset);
        break;
    }
    case OP_glVertexAttribIFormat: {
        struct {
            GLuint attribindex;
            GLint size;
            GLenum type;
            GLuint relativeoffset;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glVertexAttribIFormat(a->attribindex, a->size, a->type, a->relativeoffset);
        break;
    }
    case OP_glVertexAttribBinding: {
        struct {
            GLuint attribindex;
            GLuint bindingindex;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glVertexAttribBinding(a->attribindex, a->bindingindex);
        break;
    }
    case OP_glVertexBindingDivisor: {
        struct {
            GLuint bindingindex;
            GLuint divisor;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glVertexBindingDivisor(a->bindingindex, a->divisor);
        break;
    }
    case OP_glBlendBarrier: {
        struct {
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBlendBarrier();
        break;
    }
    case OP_glCopyImageSubData: {
        struct {
            GLuint srcName;
            GLenum srcTarget;
            GLint srcLevel;
            GLint srcX;
            GLint srcY;
            GLint srcZ;
            GLuint dstName;
            GLenum dstTarget;
            GLint dstLevel;
            GLint dstX;
            GLint dstY;
            GLint dstZ;
            GLsizei srcWidth;
            GLsizei srcHeight;
            GLsizei srcDepth;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glCopyImageSubData(a->srcName, a->srcTarget, a->srcLevel, a->srcX, a->srcY, a->srcZ, a->dstName, a->dstTarget, a->dstLevel, a->dstX, a->dstY, a->dstZ, a->srcWidth, a->srcHeight, a->srcDepth);
        break;
    }
    case OP_glDebugMessageControl: {
        glp_log_unimpl("glDebugMessageControl");
        break;
    }
    case OP_glDebugMessageInsert: {
        glp_log_unimpl("glDebugMessageInsert");
        break;
    }
    case OP_glDebugMessageCallback: {
        glp_log_unimpl("glDebugMessageCallback");
        break;
    }
    case OP_glGetDebugMessageLog: {
        glp_log_unimpl("glGetDebugMessageLog");
        break;
    }
    case OP_glPushDebugGroup: {
        glp_log_unimpl("glPushDebugGroup");
        break;
    }
    case OP_glPopDebugGroup: {
        struct {
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glPopDebugGroup();
        break;
    }
    case OP_glObjectLabel: {
        glp_log_unimpl("glObjectLabel");
        break;
    }
    case OP_glGetObjectLabel: {
        glp_log_unimpl("glGetObjectLabel");
        break;
    }
    case OP_glObjectPtrLabel: {
        glp_log_unimpl("glObjectPtrLabel");
        break;
    }
    case OP_glGetObjectPtrLabel: {
        glp_log_unimpl("glGetObjectPtrLabel");
        break;
    }
    case OP_glGetPointerv: {
        glp_log_unimpl("glGetPointerv");
        break;
    }
    case OP_glEnablei: {
        struct {
            GLenum target;
            GLuint index;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glEnablei(a->target, a->index);
        break;
    }
    case OP_glDisablei: {
        struct {
            GLenum target;
            GLuint index;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glDisablei(a->target, a->index);
        break;
    }
    case OP_glBlendEquationi: {
        struct {
            GLuint buf;
            GLenum mode;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBlendEquationi(a->buf, a->mode);
        break;
    }
    case OP_glBlendEquationSeparatei: {
        struct {
            GLuint buf;
            GLenum modeRGB;
            GLenum modeAlpha;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBlendEquationSeparatei(a->buf, a->modeRGB, a->modeAlpha);
        break;
    }
    case OP_glBlendFunci: {
        struct {
            GLuint buf;
            GLenum src;
            GLenum dst;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBlendFunci(a->buf, a->src, a->dst);
        break;
    }
    case OP_glBlendFuncSeparatei: {
        struct {
            GLuint buf;
            GLenum srcRGB;
            GLenum dstRGB;
            GLenum srcAlpha;
            GLenum dstAlpha;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glBlendFuncSeparatei(a->buf, a->srcRGB, a->dstRGB, a->srcAlpha, a->dstAlpha);
        break;
    }
    case OP_glColorMaski: {
        struct {
            GLuint index;
            GLboolean r;
            GLboolean g;
            GLboolean b;
            GLboolean a;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glColorMaski(a->index, a->r, a->g, a->b, a->a);
        break;
    }
    case OP_glIsEnabledi: {
        struct {
            GLenum target;
            GLuint index;
        } __attribute__((packed)) *a = (void *)payload;
        GLboolean r = g_gl.glIsEnabledi(a->target, a->index);
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glDrawElementsBaseVertex: {
        glp_log_unimpl("glDrawElementsBaseVertex");
        break;
    }
    case OP_glDrawRangeElementsBaseVertex: {
        glp_log_unimpl("glDrawRangeElementsBaseVertex");
        break;
    }
    case OP_glDrawElementsInstancedBaseVertex: {
        glp_log_unimpl("glDrawElementsInstancedBaseVertex");
        break;
    }
    case OP_glFramebufferTexture: {
        struct {
            GLenum target;
            GLenum attachment;
            GLuint texture;
            GLint level;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glFramebufferTexture(a->target, a->attachment, a->texture, a->level);
        break;
    }
    case OP_glPrimitiveBoundingBox: {
        struct {
            GLfloat minX;
            GLfloat minY;
            GLfloat minZ;
            GLfloat minW;
            GLfloat maxX;
            GLfloat maxY;
            GLfloat maxZ;
            GLfloat maxW;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glPrimitiveBoundingBox(a->minX, a->minY, a->minZ, a->minW, a->maxX, a->maxY, a->maxZ, a->maxW);
        break;
    }
    case OP_glGetGraphicsResetStatus: {
        struct {
        } __attribute__((packed)) *a = (void *)payload;
        GLenum r = g_gl.glGetGraphicsResetStatus();
        memcpy(reply, &r, sizeof(r));
        *reply_len = sizeof(r);
        break;
    }
    case OP_glReadnPixels: {
        glp_log_unimpl("glReadnPixels");
        break;
    }
    case OP_glGetnUniformfv: {
        glp_log_unimpl("glGetnUniformfv");
        break;
    }
    case OP_glGetnUniformiv: {
        glp_log_unimpl("glGetnUniformiv");
        break;
    }
    case OP_glGetnUniformuiv: {
        glp_log_unimpl("glGetnUniformuiv");
        break;
    }
    case OP_glMinSampleShading: {
        struct {
            GLfloat value;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glMinSampleShading(a->value);
        break;
    }
    case OP_glPatchParameteri: {
        struct {
            GLenum pname;
            GLint value;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glPatchParameteri(a->pname, a->value);
        break;
    }
    case OP_glTexParameterIiv: {
        glp_log_unimpl("glTexParameterIiv");
        break;
    }
    case OP_glTexParameterIuiv: {
        glp_log_unimpl("glTexParameterIuiv");
        break;
    }
    case OP_glGetTexParameterIiv: {
        glp_log_unimpl("glGetTexParameterIiv");
        break;
    }
    case OP_glGetTexParameterIuiv: {
        glp_log_unimpl("glGetTexParameterIuiv");
        break;
    }
    case OP_glSamplerParameterIiv: {
        glp_log_unimpl("glSamplerParameterIiv");
        break;
    }
    case OP_glSamplerParameterIuiv: {
        glp_log_unimpl("glSamplerParameterIuiv");
        break;
    }
    case OP_glGetSamplerParameterIiv: {
        glp_log_unimpl("glGetSamplerParameterIiv");
        break;
    }
    case OP_glGetSamplerParameterIuiv: {
        glp_log_unimpl("glGetSamplerParameterIuiv");
        break;
    }
    case OP_glTexBuffer: {
        struct {
            GLenum target;
            GLenum internalformat;
            GLuint buffer;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glTexBuffer(a->target, a->internalformat, a->buffer);
        break;
    }
    case OP_glTexBufferRange: {
        struct {
            GLenum target;
            GLenum internalformat;
            GLuint buffer;
            GLintptr offset;
            GLsizeiptr size;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glTexBufferRange(a->target, a->internalformat, a->buffer, a->offset, a->size);
        break;
    }
    case OP_glTexStorage3DMultisample: {
        struct {
            GLenum target;
            GLsizei samples;
            GLenum internalformat;
            GLsizei width;
            GLsizei height;
            GLsizei depth;
            GLboolean fixedsamplelocations;
        } __attribute__((packed)) *a = (void *)payload;
        g_gl.glTexStorage3DMultisample(a->target, a->samples, a->internalformat, a->width, a->height, a->depth, a->fixedsamplelocations);
        break;
    }
    default:
        glp_dispatch_manual(opcode, payload, len, fd_in,
                            reply, reply_cap, reply_len);
        break;
    }
}
