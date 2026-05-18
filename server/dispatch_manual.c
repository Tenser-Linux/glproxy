

#include "server.h"
#include "gl_funcs.h"
#include "glproxy_proto.h"
#include "gl_pixel_size.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

void glp_dispatch_manual(uint16_t opcode, const void *payload, uint32_t len,
                         int fd_in, void *reply, uint32_t reply_cap,
                         uint32_t *reply_len)
{
    (void)reply_cap;
    *reply_len = 0;
    switch (opcode) {
    case OP_glp_set_output_dmabuf: {
        if (len < sizeof(struct glp_set_output_dmabuf_args) || fd_in < 0) {
            fprintf(stderr, "glproxy-srv: set_output_dmabuf bad args "
                    "(len=%u fd=%d)\n", len, fd_in);
            ((int32_t *)reply)[0] = -1;
            *reply_len = 4;
            return;
        }
        const struct glp_set_output_dmabuf_args *a = payload;
        int rc = glp_set_output_dmabuf(fd_in, a->width, a->height,
                                       a->stride, a->fourcc);
        ((int32_t *)reply)[0] = rc;
        *reply_len = 4;
        break;
    }
    case OP_glp_present: {
        int rc = glp_present();
        ((int32_t *)reply)[0] = rc;
        *reply_len = 4;
        break;
    }
    case OP_glp_set_panel_swizzle: {
        if (len < sizeof(uint32_t)) {
            ((int32_t *)reply)[0] = -1;
        } else {
            extern void glp_set_thread_identity_blit(int v);
            uint32_t identity = *(const uint32_t *)payload;
            glp_set_thread_identity_blit((int)identity);
            ((int32_t *)reply)[0] = 0;
        }
        *reply_len = 4;
        break;
    }
    case OP_glp_create_image_dmabuf: {
        struct glp_create_image_reply *out = reply;
        if (len < sizeof(struct glp_create_image_dmabuf_args)) {
            out->status = -1; out->pad = 0; out->handle = 0;
        } else {
            glp_image_create_dmabuf(
                (const struct glp_create_image_dmabuf_args *)payload,
                fd_in, out);
        }
        *reply_len = sizeof(struct glp_create_image_reply);
        break;
    }
    case OP_glp_destroy_image: {
        const struct glp_destroy_image_args *a = payload;
        glp_image_destroy(a->handle);
        ((int32_t *)reply)[0] = 0;
        *reply_len = 4;
        break;
    }
    case OP_glEGLImageTargetTexture2DOES: {
        const struct glp_image_target_args *a = payload;
        glp_image_target_texture_2d(a->target, a->handle);
        break;
    }
    case OP_glEGLImageTargetRenderbufferStorageOES: {
        const struct glp_image_target_args *a = payload;
        glp_image_target_renderbuffer(a->target, a->handle);
        break;
    }
    case OP_glBufferData: {
        const char *p = payload;
        GLenum target;     memcpy(&target, p,      4);
        int64_t s64;       memcpy(&s64,    p + 4,  8);
        GLenum usage;      memcpy(&usage,  p + 12, 4);
        size_t hsz = 16;
        const void *data = (len > hsz) ? (p + hsz) : NULL;
        if (target == 0x88EB ) {
            static int dbg_n = 0;
            if (dbg_n < 5) {
                fprintf(stderr, "glproxy-srv: glBufferData PIXEL_PACK "
                        "size=%lld usage=0x%x data=%p\n",
                        (long long)s64, usage, data);
                dbg_n++;
            }
        }
        g_gl.glBufferData(target, (GLsizeiptr)s64, data, usage);
        break;
    }
    case OP_glBufferSubData: {
        const char *p = payload;
        GLenum target; memcpy(&target, p,      4);
        int64_t off;   memcpy(&off,   p + 4,  8);
        int64_t sz;    memcpy(&sz,    p + 12, 8);
        size_t hsz = 20;
        const void *data = (len > hsz) ? (p + hsz) : NULL;
        g_gl.glBufferSubData(target, (GLintptr)off, (GLsizeiptr)sz, data);
        break;
    }
    case OP_glShaderSource: {
        const char *p = payload;
        GLuint shader; memcpy(&shader, p, 4); p += 4;
        GLsizei count; memcpy(&count,  p, 4); p += 4;
        const GLchar **strs = malloc(count * sizeof(*strs));
        GLint *lens = malloc(count * sizeof(*lens));
        for (int i = 0; i < count; i++) {
            GLint l; memcpy(&l, p, 4); p += 4;
            lens[i] = l;
            strs[i] = (const GLchar *)p;
            p += l;
        }
        g_gl.glShaderSource(shader, count, strs, lens);
        free(strs); free(lens);
        break;
    }
    case OP_glBindAttribLocation: {
        const char *p = payload;
        GLuint program, index;
        memcpy(&program, p,     4);
        memcpy(&index,   p + 4, 4);
        const GLchar *name = (const GLchar *)(p + 8);
        g_gl.glBindAttribLocation(program, index, name);
        break;
    }
    case OP_glGetUniformLocation:
    case OP_glGetAttribLocation: {
        const char *p = payload;
        GLuint program; memcpy(&program, p, 4);
        const GLchar *name = (const GLchar *)(p + 4);
        GLint loc = (opcode == OP_glGetUniformLocation)
            ? g_gl.glGetUniformLocation(program, name)
            : g_gl.glGetAttribLocation(program, name);
        memcpy(reply, &loc, sizeof(loc));
        *reply_len = sizeof(loc);
        break;
    }
    case OP_glGetShaderInfoLog:
    case OP_glGetProgramInfoLog: {
        struct __attribute__((packed)) { GLuint id; GLsizei bufSize; } *a = (void *)payload;
        GLsizei n = 0;
        char *log_dst = (char *)reply + 4;
        if (opcode == OP_glGetShaderInfoLog)
            g_gl.glGetShaderInfoLog(a->id, a->bufSize, &n, log_dst);
        else
            g_gl.glGetProgramInfoLog(a->id, a->bufSize, &n, log_dst);
        memcpy(reply, &n, 4);
        *reply_len = 4 + (n > 0 ? n : 0);
        break;
    }
    case OP_glUniformMatrix2fv:
    case OP_glUniformMatrix3fv:
    case OP_glUniformMatrix4fv: {
        const char *p = payload;
        GLint loc;     memcpy(&loc,   p,     4);
        GLsizei count; memcpy(&count, p + 4, 4);
        uint32_t t;    memcpy(&t,     p + 8, 4);
        const GLfloat *v = (const GLfloat *)(p + 12);
        if (opcode == OP_glUniformMatrix2fv)
            g_gl.glUniformMatrix2fv(loc, count, (GLboolean)t, v);
        else if (opcode == OP_glUniformMatrix3fv)
            g_gl.glUniformMatrix3fv(loc, count, (GLboolean)t, v);
        else
            g_gl.glUniformMatrix4fv(loc, count, (GLboolean)t, v);
        break;
    }
    case OP_glUniform1fv: case OP_glUniform2fv:
    case OP_glUniform3fv: case OP_glUniform4fv:
    case OP_glUniform1iv: case OP_glUniform2iv:
    case OP_glUniform3iv: case OP_glUniform4iv: {
        const char *p = payload;
        GLint loc;     memcpy(&loc,   p,     4);
        GLsizei count; memcpy(&count, p + 4, 4);
        const void *v = p + 8;
        switch (opcode) {
        case OP_glUniform1fv: g_gl.glUniform1fv(loc, count, v); break;
        case OP_glUniform2fv: g_gl.glUniform2fv(loc, count, v); break;
        case OP_glUniform3fv: g_gl.glUniform3fv(loc, count, v); break;
        case OP_glUniform4fv: g_gl.glUniform4fv(loc, count, v); break;
        case OP_glUniform1iv: g_gl.glUniform1iv(loc, count, v); break;
        case OP_glUniform2iv: g_gl.glUniform2iv(loc, count, v); break;
        case OP_glUniform3iv: g_gl.glUniform3iv(loc, count, v); break;
        case OP_glUniform4iv: g_gl.glUniform4iv(loc, count, v); break;
        }
        break;
    }
    case OP_glReadPixels: {


        struct __attribute__((packed)) {
            GLint x, y; GLsizei w, h; GLenum format, type;
        } *a = (void *)payload;
        if (len >= sizeof(*a) + 4 + 8) {
            uint32_t flag;
            uint64_t off;
            memcpy(&flag, (char *)payload + sizeof(*a),     4);
            memcpy(&off,  (char *)payload + sizeof(*a) + 4, 8);
            if (flag) {
                static int dbg_n = 0;
                if (dbg_n < 5) {
                    GLint fb=-1, pbo=-1, vp[4]={0,0,0,0};
                    GLint impl_fmt=-1, impl_type=-1;
                    GLenum st;
                    g_gl.glGetIntegerv(GL_FRAMEBUFFER_BINDING, &fb);
                    g_gl.glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &pbo);
                    g_gl.glGetIntegerv(GL_VIEWPORT, vp);
                    st = g_gl.glCheckFramebufferStatus(GL_FRAMEBUFFER);

                    g_gl.glGetIntegerv(GL_IMPLEMENTATION_COLOR_READ_FORMAT, &impl_fmt);
                    g_gl.glGetIntegerv(GL_IMPLEMENTATION_COLOR_READ_TYPE,   &impl_type);
                    fprintf(stderr, "glproxy-srv: glReadPixels PBO path "
                            "%dx%d off=%llu fb=%d pbo=%d "
                            "vp=%d,%d,%d,%d fb_status=0x%x "
                            "impl_fmt=0x%x impl_type=0x%x req_fmt=0x%x "
                            "req_type=0x%x\n",
                            a->w, a->h, (unsigned long long)off,
                            fb, pbo, vp[0], vp[1], vp[2], vp[3], st,
                            impl_fmt, impl_type, a->format, a->type);
                    dbg_n++;
                }
                g_gl.glReadPixels(a->x, a->y, a->w, a->h, a->format,
                                  a->type, (void *)(uintptr_t)off);
                GLenum err = g_gl.glGetError();
                if (err) fprintf(stderr, "glproxy-srv: glReadPixels PBO err=0x%x\n", err);
                *reply_len = 0;
                break;
            }
        }
        size_t bpp = glp_bytes_per_pixel(a->format, a->type);
        size_t total = (size_t)a->w * a->h * bpp;
        if (total > reply_cap) {
            fprintf(stderr, "glproxy-srv: glReadPixels %zu > cap %u, "
                    "truncating\n", total, reply_cap);
            total = reply_cap;
        }
        g_gl.glReadPixels(a->x, a->y, a->w, a->h, a->format, a->type, reply);
        *reply_len = (uint32_t)total;
        break;
    }
    case OP_glMapBufferRange: {


        struct __attribute__((packed)) {
            GLenum target; GLintptr offset; GLsizeiptr length;
        } *a = (void *)payload;
        {
            static int dbg_n = 0;
            if (dbg_n < 5) {
                fprintf(stderr, "glproxy-srv: glMapBufferRange target=0x%x "
                        "off=%lld len=%lld\n",
                        a->target, (long long)a->offset, (long long)a->length);
                dbg_n++;
            }
        }
        size_t total = (size_t)a->length;
        if (total > reply_cap) {
            fprintf(stderr, "glproxy-srv: glMapBufferRange %zu > cap %u, "
                    "truncating\n", total, reply_cap);
            total = reply_cap;
        }
        void *p = g_gl.glMapBufferRange(a->target, a->offset, a->length,
                                        GL_MAP_READ_BIT);
        if (p) {
            memcpy(reply, p, total);
            g_gl.glUnmapBuffer(a->target);
        } else {
            fprintf(stderr, "glproxy-srv: glMapBufferRange returned NULL "
                    "(target=0x%x off=%lld len=%lld)\n",
                    a->target, (long long)a->offset, (long long)a->length);
            memset(reply, 0, total);
        }
        *reply_len = (uint32_t)total;
        break;
    }
    case OP_glUnmapBuffer: {


        struct __attribute__((packed)) { GLenum target; } *a = (void *)payload;
        (void)a;
        GLboolean ret = GL_TRUE;
        memcpy(reply, &ret, sizeof(ret));
        *reply_len = sizeof(ret);
        break;
    }
    case OP_glBindBuffer: {
        GLenum target; GLuint buf;
        memcpy(&target, payload,     4);
        memcpy(&buf,    (char *)payload + 4, 4);
        g_gl.glBindBuffer(target, buf);
        break;
    }
    case OP_glEnableVertexAttribArray: {
        GLuint i; memcpy(&i, payload, 4);
        g_gl.glEnableVertexAttribArray(i);
        break;
    }
    case OP_glDisableVertexAttribArray: {
        GLuint i; memcpy(&i, payload, 4);
        g_gl.glDisableVertexAttribArray(i);
        break;
    }
    case OP_glDrawArrays: {
        struct __attribute__((packed)) {
            GLenum mode; GLint first; GLsizei count;
        } *a = (void *)payload;
        g_gl.glDrawArrays(a->mode, a->first, a->count);
        break;
    }
    case OP_glVertexAttribPointer: {
        struct __attribute__((packed)) {
            GLuint index; GLint size; GLenum type;
            GLboolean normalized; GLsizei stride; uint64_t ptr;
        } *a = (void *)payload;
        g_gl.glVertexAttribPointer(a->index, a->size, a->type, a->normalized,
                                   a->stride, (const void *)(uintptr_t)a->ptr);
        break;
    }
    case OP_glDrawElements: {
        struct __attribute__((packed)) {
            GLenum mode; GLsizei count; GLenum type; uint64_t ptr;
        } *a = (void *)payload;
        g_gl.glDrawElements(a->mode, a->count, a->type,
                            (const void *)(uintptr_t)a->ptr);
        break;
    }
    case OP_glTexImage2D: {
        const char *p = payload;
        GLenum target;       memcpy(&target,         p,    4); p += 4;
        GLint level;         memcpy(&level,          p,    4); p += 4;
        GLint internalformat;memcpy(&internalformat, p,    4); p += 4;
        GLsizei width;       memcpy(&width,          p,    4); p += 4;
        GLsizei height;      memcpy(&height,         p,    4); p += 4;
        GLint border;        memcpy(&border,         p,    4); p += 4;
        GLenum format;       memcpy(&format,         p,    4); p += 4;
        GLenum type;         memcpy(&type,           p,    4); p += 4;
        uint64_t db;         memcpy(&db,             p,    8); p += 8;
        const void *pixels = db ? p : NULL;
        g_gl.glTexImage2D(target, level, internalformat, width, height,
                          border, format, type, pixels);
        break;
    }
    case OP_glTexSubImage2D: {
        const char *p = payload;
        GLenum target; GLint level, xo, yo; GLsizei width, height;
        GLenum format, type; uint64_t db;
        memcpy(&target, p,  4); p += 4;
        memcpy(&level,  p,  4); p += 4;
        memcpy(&xo,     p,  4); p += 4;
        memcpy(&yo,     p,  4); p += 4;
        memcpy(&width,  p,  4); p += 4;
        memcpy(&height, p,  4); p += 4;
        memcpy(&format, p,  4); p += 4;
        memcpy(&type,   p,  4); p += 4;
        memcpy(&db,     p,  8); p += 8;
        const void *pixels = db ? p : NULL;
        g_gl.glTexSubImage2D(target, level, xo, yo, width, height,
                             format, type, pixels);
        break;
    }
    case OP_glGetString: {
        GLenum name; memcpy(&name, payload, 4);
        const GLubyte *s = g_gl.glGetString(name);
        uint32_t n = s ? (uint32_t)strlen((const char *)s) : 0;
        if (n > reply_cap - 4) n = reply_cap - 4;
        memcpy(reply, &n, 4);
        if (n) memcpy((char *)reply + 4, s, n);
        *reply_len = 4 + n;
        break;
    }
    case OP_glGetIntegerv:
    case OP_glGetFloatv:
    case OP_glGetBooleanv: {
        GLenum pname; memcpy(&pname, payload, 4);
        size_t count = glp_get_pname_count(pname);
        char *body = (char *)reply + 4;
        if (opcode == OP_glGetIntegerv) {
            g_gl.glGetIntegerv(pname, (GLint *)body);
            *reply_len = 4 + count * sizeof(GLint);
        } else if (opcode == OP_glGetFloatv) {
            g_gl.glGetFloatv(pname, (GLfloat *)body);
            *reply_len = 4 + count * sizeof(GLfloat);
        } else {
            g_gl.glGetBooleanv(pname, (GLboolean *)body);
            *reply_len = 4 + count * sizeof(GLboolean);
        }
        uint32_t c32 = (uint32_t)count;
        memcpy(reply, &c32, 4);
        break;
    }
    case OP_glp_query_dmabuf_formats: {
        struct glp_query_formats_reply *out = reply;
        int n = glp_query_dmabuf_formats(GLP_MAX_DMABUF_FORMATS, out->formats);
        out->num_formats = n;
        *reply_len = sizeof(*out);
        break;
    }
    case OP_glp_query_dmabuf_modifiers: {
        const struct glp_query_modifiers_args *a = payload;
        struct glp_query_modifiers_reply *out = reply;
        int n = glp_query_dmabuf_modifiers(a->format,
                                           GLP_MAX_DMABUF_MODIFIERS,
                                           out->modifiers,
                                           out->external_only);
        out->num_modifiers = n;
        out->pad = 0;
        *reply_len = sizeof(*out);
        break;
    }
    case OP_glDrawBuffers: {
        GLsizei n; memcpy(&n, payload, 4);
        const GLenum *bufs = (const GLenum *)((const char *)payload + 4);
        g_gl.glDrawBuffers(n, bufs);
        break;
    }
    case OP_glFenceSync: {
        struct __attribute__((packed)) { GLenum condition; GLbitfield flags; } *a
            = (void *)payload;
        GLsync s = g_gl.glFenceSync(a->condition, a->flags);
        uint64_t h = (uint64_t)(uintptr_t)s;
        memcpy(reply, &h, 8);
        *reply_len = 8;
        break;
    }
    case OP_glClientWaitSync: {
        struct __attribute__((packed)) {
            uint64_t handle; GLbitfield flags; uint32_t pad; uint64_t timeout;
        } *a = (void *)payload;
        GLenum ret = g_gl.glClientWaitSync((GLsync)(uintptr_t)a->handle,
                                           a->flags, a->timeout);
        memcpy(reply, &ret, 4);
        *reply_len = 4;
        break;
    }
    case OP_glWaitSync: {
        struct __attribute__((packed)) {
            uint64_t handle; GLbitfield flags; uint32_t pad; uint64_t timeout;
        } *a = (void *)payload;
        g_gl.glWaitSync((GLsync)(uintptr_t)a->handle, a->flags, a->timeout);
        break;
    }
    case OP_glDeleteSync: {
        uint64_t handle; memcpy(&handle, payload, 8);
        g_gl.glDeleteSync((GLsync)(uintptr_t)handle);
        break;
    }
    case OP_glIsSync: {
        uint64_t handle; memcpy(&handle, payload, 8);
        GLboolean ret = g_gl.glIsSync((GLsync)(uintptr_t)handle);
        memcpy(reply, &ret, sizeof(ret));
        *reply_len = sizeof(ret);
        break;
    }
        default:
        fprintf(stderr, "glproxy-srv: unknown opcode 0x%x\n", opcode);
        break;
    }
}
