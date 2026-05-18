

#define GL_GLEXT_PROTOTYPES
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "glproxy_proto.h"
#include "transport.h"
#include "gl_pixel_size.h"
#include <stdio.h>

void glBufferData(GLenum target, GLsizeiptr size, const void *data, GLenum usage)
{

    size_t hsz = 4 + 8 + 4;
    size_t total = hsz + (data ? (size_t)size : 0);
    char *buf = malloc(total);
    memcpy(buf,         &target, 4);
    int64_t s64 = size; memcpy(buf + 4, &s64, 8);
    memcpy(buf + 12,    &usage,  4);
    if (data) memcpy(buf + hsz, data, size);
    glp_send_cmd(OP_glBufferData, 0, buf, total);
    free(buf);
}

void glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const void *data)
{

    size_t hsz = 4 + 8 + 8;
    size_t total = hsz + (size > 0 ? (size_t)size : 0);
    char *buf = malloc(total);
    memcpy(buf,        &target, 4);
    int64_t o64 = offset, s64 = size;
    memcpy(buf + 4,    &o64, 8);
    memcpy(buf + 12,   &s64, 8);
    if (size > 0 && data) memcpy(buf + hsz, data, size);
    glp_send_cmd(OP_glBufferSubData, 0, buf, total);
    free(buf);
}

static int glp_debug_shaders(void)
{
    static int cached = -1;
    if (cached < 0) {
        const char *e = getenv("GLPROXY_DEBUG_SHADERS");
        cached = (e && *e && *e != '0') ? 1 : 0;
    }
    return cached;
}

void glShaderSource(GLuint shader, GLsizei count,
                    const GLchar *const *strings, const GLint *length)
{

    GLint *lens = malloc(count * sizeof(GLint));
    size_t total = 8;
    for (int i = 0; i < count; i++) {
        lens[i] = (length && length[i] >= 0) ? length[i] : (GLint)strlen(strings[i]);
        total += 4 + lens[i];
    }
    char *buf = malloc(total), *p = buf;
    memcpy(p, &shader, 4); p += 4;
    memcpy(p, &count,  4); p += 4;
    for (int i = 0; i < count; i++) {
        memcpy(p, &lens[i], 4); p += 4;
        if (lens[i] > 0) { memcpy(p, strings[i], lens[i]); p += lens[i]; }
    }
    glp_send_cmd(OP_glShaderSource, 0, buf, total);
    if (glp_debug_shaders()) {
        size_t total_src = 0;
        for (int i = 0; i < count; i++) total_src += lens[i];
        fprintf(stderr,
            "[glproxy] glShaderSource shader=%u count=%d total_bytes=%zu\n",
            shader, count, total_src);
        for (int i = 0; i < count; i++) {
            fprintf(stderr, "[glproxy]   --- chunk %d (%d bytes) ---\n", i, lens[i]);
            fwrite(strings[i], 1, lens[i], stderr);
            if (lens[i] && strings[i][lens[i] - 1] != '\n') fputc('\n', stderr);
        }
        fprintf(stderr, "[glproxy]   --- end shader %u ---\n", shader);
        fflush(stderr);
    }
    free(buf); free(lens);
}

void glBindAttribLocation(GLuint program, GLuint index, const GLchar *name)
{
    size_t nlen = strlen(name) + 1;
    size_t total = 8 + nlen;
    char *buf = malloc(total);
    memcpy(buf,     &program, 4);
    memcpy(buf + 4, &index,   4);
    memcpy(buf + 8, name, nlen);
    glp_send_cmd(OP_glBindAttribLocation, 0, buf, total);
    free(buf);
}

static GLint get_loc(uint16_t opcode, GLuint program, const GLchar *name)
{
    size_t nlen = strlen(name) + 1;
    size_t total = 4 + nlen;
    char *buf = malloc(total);
    memcpy(buf,     &program, 4);
    memcpy(buf + 4, name, nlen);
    GLint loc = -1;
    glp_call(opcode, buf, total, &loc, sizeof(loc));
    free(buf);
    return loc;
}

GLint glGetUniformLocation(GLuint program, const GLchar *name)
{ return get_loc(OP_glGetUniformLocation, program, name); }

GLint glGetAttribLocation(GLuint program, const GLchar *name)
{ return get_loc(OP_glGetAttribLocation, program, name); }

static void get_info_log(uint16_t opcode, GLuint id, GLsizei bufSize,
                         GLsizei *length, GLchar *log)
{
    struct __attribute__((packed)) { GLuint id; GLsizei bufSize; } args;
    args.id = id; args.bufSize = bufSize;

    char *reply = malloc(4 + (size_t)bufSize);
    glp_call(opcode, &args, sizeof(args), reply, 4 + bufSize);
    GLsizei n; memcpy(&n, reply, 4);
    if (length) *length = n;
    if (log && n > 0) memcpy(log, reply + 4, n);
    if (glp_debug_shaders() && n > 0) {
        const char *kind = (opcode == OP_glGetShaderInfoLog) ? "shader" : "program";
        fprintf(stderr, "[glproxy] %s %u info log (%d bytes):\n", kind, id, (int)n);
        fwrite(reply + 4, 1, (size_t)n, stderr);
        if (((char *)reply + 4)[n - 1] != '\n') fputc('\n', stderr);
        fflush(stderr);
    }
    free(reply);
}

void glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *log)
{ get_info_log(OP_glGetShaderInfoLog, shader, bufSize, length, log); }

void glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *log)
{ get_info_log(OP_glGetProgramInfoLog, program, bufSize, length, log); }


static void uniform_matrix_send(uint16_t op, GLint loc, GLsizei count,
                                GLboolean transpose, const GLfloat *v,
                                size_t floats_per_matrix)
{
    uint32_t hsz = 12;
    uint32_t bytes = (uint32_t)count * floats_per_matrix * sizeof(GLfloat);
    uint32_t total = hsz + bytes;
    char *buf = malloc(total);
    memcpy(buf,     &loc,   4);
    memcpy(buf + 4, &count, 4);
    uint32_t t = transpose ? 1 : 0;
    memcpy(buf + 8, &t,     4);
    if (bytes) memcpy(buf + hsz, v, bytes);
    glp_send_cmd(op, 0, buf, total);
    free(buf);
}

void glUniformMatrix2fv(GLint loc, GLsizei n, GLboolean t, const GLfloat *v)
{ uniform_matrix_send(OP_glUniformMatrix2fv, loc, n, t, v,  4); }
void glUniformMatrix3fv(GLint loc, GLsizei n, GLboolean t, const GLfloat *v)
{ uniform_matrix_send(OP_glUniformMatrix3fv, loc, n, t, v,  9); }
void glUniformMatrix4fv(GLint loc, GLsizei n, GLboolean t, const GLfloat *v)
{ uniform_matrix_send(OP_glUniformMatrix4fv, loc, n, t, v, 16); }


static void uniform_array_send(uint16_t op, GLint loc, GLsizei count,
                               const void *data, size_t bytes_per_call)
{
    uint32_t hsz = 8;
    uint32_t bytes = (uint32_t)count * bytes_per_call;
    uint32_t total = hsz + bytes;
    char *buf = malloc(total);
    memcpy(buf,     &loc,   4);
    memcpy(buf + 4, &count, 4);
    if (bytes) memcpy(buf + hsz, data, bytes);
    glp_send_cmd(op, 0, buf, total);
    free(buf);
}
void glUniform1fv(GLint loc, GLsizei n, const GLfloat *v) { uniform_array_send(OP_glUniform1fv, loc, n, v, 1*4); }
void glUniform2fv(GLint loc, GLsizei n, const GLfloat *v) { uniform_array_send(OP_glUniform2fv, loc, n, v, 2*4); }
void glUniform3fv(GLint loc, GLsizei n, const GLfloat *v) { uniform_array_send(OP_glUniform3fv, loc, n, v, 3*4); }
void glUniform4fv(GLint loc, GLsizei n, const GLfloat *v) { uniform_array_send(OP_glUniform4fv, loc, n, v, 4*4); }
void glUniform1iv(GLint loc, GLsizei n, const GLint   *v) { uniform_array_send(OP_glUniform1iv, loc, n, v, 1*4); }
void glUniform2iv(GLint loc, GLsizei n, const GLint   *v) { uniform_array_send(OP_glUniform2iv, loc, n, v, 2*4); }
void glUniform3iv(GLint loc, GLsizei n, const GLint   *v) { uniform_array_send(OP_glUniform3iv, loc, n, v, 3*4); }
void glUniform4iv(GLint loc, GLsizei n, const GLint   *v) { uniform_array_send(OP_glUniform4iv, loc, n, v, 4*4); }

static GLuint g_pixel_pack_buffer;

void glReadPixels(GLint x, GLint y, GLsizei w, GLsizei h,
                  GLenum format, GLenum type, void *pixels)
{
    size_t bpp = glp_bytes_per_pixel(format, type);
    size_t expected = bpp ? (size_t)w * h * bpp : 0;
    if (!expected) {
        fprintf(stderr, "glproxy: glReadPixels unknown fmt 0x%x type 0x%x\n",
                format, type);
        return;
    }


    if (g_pixel_pack_buffer) {
        static int dbg_n = 0;
        if (dbg_n < 5) {
            fprintf(stderr, "glproxy/cli: glReadPixels PBO path %dx%d "
                    "pbo=%u\n", w, h, g_pixel_pack_buffer);
            dbg_n++;
        }
        struct __attribute__((packed)) {
            GLint x, y; GLsizei w, h; GLenum format, type;
            uint32_t pbo_flag; uint64_t offset;
        } args = { x, y, w, h, format, type, 1u, (uint64_t)(uintptr_t)pixels };
        glp_send_cmd(OP_glReadPixels, 0, &args, sizeof(args));
        return;
    }

    if (!pixels) return;
    struct __attribute__((packed)) {
        GLint x, y; GLsizei w, h; GLenum format, type;
    } args = { x, y, w, h, format, type };
    glp_call(OP_glReadPixels, &args, sizeof(args), pixels, expected);
}


#define GLP_MAX_ATTRIBS 16

struct glp_attrib_state {
    int enabled;
    int is_client;
    GLint size;
    GLenum type;
    GLboolean normalized;
    GLsizei stride;
    const void *ptr;
};
static struct glp_attrib_state g_attribs[GLP_MAX_ATTRIBS];
static GLuint g_array_buffer;
static GLuint g_emul_vbo[GLP_MAX_ATTRIBS];
static int g_emul_inited;

static int gl_type_bytes(GLenum t)
{
    switch (t) {
    case GL_BYTE: case GL_UNSIGNED_BYTE: return 1;
    case GL_SHORT: case GL_UNSIGNED_SHORT: case GL_HALF_FLOAT: return 2;
    case GL_INT: case GL_UNSIGNED_INT: case GL_FLOAT: case GL_FIXED: return 4;
    }
    return 0;
}

void glBindBuffer(GLenum target, GLuint buffer)
{
    if (target == GL_ARRAY_BUFFER) g_array_buffer = buffer;
    if (target == GL_PIXEL_PACK_BUFFER) {
        g_pixel_pack_buffer = buffer;
        static int dbg_n = 0;
        if (dbg_n < 8) {
            fprintf(stderr, "glproxy/cli: glBindBuffer PIXEL_PACK=%u\n", buffer);
            dbg_n++;
        }
    }


    struct __attribute__((packed)) { GLenum t; GLuint b; } a = { target, buffer };
    glp_send_cmd(OP_glBindBuffer, 0, &a, sizeof(a));
}

void glEnableVertexAttribArray(GLuint index)
{
    if (index < GLP_MAX_ATTRIBS) g_attribs[index].enabled = 1;
    glp_send_cmd(OP_glEnableVertexAttribArray, 0, &index, sizeof(index));
}

void glDisableVertexAttribArray(GLuint index)
{
    if (index < GLP_MAX_ATTRIBS) g_attribs[index].enabled = 0;
    glp_send_cmd(OP_glDisableVertexAttribArray, 0, &index, sizeof(index));
}

void glVertexAttribPointer(GLuint index, GLint size, GLenum type,
                           GLboolean normalized, GLsizei stride,
                           const void *pointer)
{
    if (index < GLP_MAX_ATTRIBS) {
        g_attribs[index].size = size;
        g_attribs[index].type = type;
        g_attribs[index].normalized = normalized;
        g_attribs[index].stride = stride;
        g_attribs[index].ptr = pointer;
        g_attribs[index].is_client = (g_array_buffer == 0);
    }


    struct __attribute__((packed)) {
        GLuint index; GLint size; GLenum type;
        GLboolean normalized; GLsizei stride; uint64_t ptr;
    } args = { index, size, type, normalized, stride,
               (uint64_t)(uintptr_t)pointer };
    glp_send_cmd(OP_glVertexAttribPointer, 0, &args, sizeof(args));
}

static void emit_client_arrays(GLint first, GLsizei count)
{
    if (!g_emul_inited) {

        struct { GLsizei n; } __attribute__((packed)) args = { GLP_MAX_ATTRIBS };
        glp_call(OP_glGenBuffers, &args, sizeof(args),
                 g_emul_vbo, sizeof(g_emul_vbo));
        g_emul_inited = 1;
    }
    GLuint saved = g_array_buffer;
    for (int i = 0; i < GLP_MAX_ATTRIBS; i++) {
        struct glp_attrib_state *a = &g_attribs[i];
        if (!a->enabled || !a->is_client) continue;
        GLsizei stride = a->stride;
        if (stride == 0) stride = a->size * gl_type_bytes(a->type);
        if (stride <= 0) continue;
        GLsizei total = (first + count) * stride;
        if (total <= 0 || !a->ptr) continue;
        glBindBuffer(GL_ARRAY_BUFFER, g_emul_vbo[i]);
        glBufferData(GL_ARRAY_BUFFER, total, a->ptr, GL_STREAM_DRAW);

        struct __attribute__((packed)) {
            GLuint index; GLint size; GLenum type;
            GLboolean normalized; GLsizei stride; uint64_t ptr;
        } va = { i, a->size, a->type, a->normalized, a->stride, 0 };
        glp_send_cmd(OP_glVertexAttribPointer, 0, &va, sizeof(va));
    }
    glBindBuffer(GL_ARRAY_BUFFER, saved);
}

void glDrawArrays(GLenum mode, GLint first, GLsizei count)
{
    int has_client = 0;
    for (int i = 0; i < GLP_MAX_ATTRIBS; i++)
        if (g_attribs[i].enabled && g_attribs[i].is_client) { has_client = 1; break; }
    if (has_client) emit_client_arrays(first, count);
    struct __attribute__((packed)) { GLenum mode; GLint first; GLsizei count; }
        args = { mode, first, count };
    glp_send_cmd(OP_glDrawArrays, 0, &args, sizeof(args));
}


void glDrawElements(GLenum mode, GLsizei count, GLenum type, const void *indices)
{


    struct __attribute__((packed)) {
        GLenum mode; GLsizei count; GLenum type; uint64_t ptr;
    } args = { mode, count, type, (uint64_t)(uintptr_t)indices };
    glp_send_cmd(OP_glDrawElements, 0, &args, sizeof(args));
}

void glTexImage2D(GLenum target, GLint level, GLint internalformat,
                  GLsizei width, GLsizei height, GLint border,
                  GLenum format, GLenum type, const void *pixels)
{


    size_t bpp = glp_bytes_per_pixel(format, type);
    size_t data_bytes = (pixels && bpp) ? (size_t)width * height * bpp : 0;
    if (pixels && !bpp)
        fprintf(stderr, "glproxy: glTexImage2D unknown fmt 0x%x type 0x%x — "
                "sending no data\n", format, type);
    size_t hsz = 4*8 + 8;
    size_t total = hsz + data_bytes;
    char *buf = malloc(total), *p = buf;
    GLenum t = target; memcpy(p, &t, 4); p += 4;
    memcpy(p, &level, 4); p += 4;
    memcpy(p, &internalformat, 4); p += 4;
    memcpy(p, &width, 4); p += 4;
    memcpy(p, &height, 4); p += 4;
    memcpy(p, &border, 4); p += 4;
    memcpy(p, &format, 4); p += 4;
    memcpy(p, &type, 4); p += 4;
    uint64_t db = data_bytes; memcpy(p, &db, 8); p += 8;
    if (data_bytes) memcpy(p, pixels, data_bytes);
    glp_send_cmd(OP_glTexImage2D, 0, buf, total);
    free(buf);
}

void glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset,
                     GLsizei width, GLsizei height, GLenum format, GLenum type,
                     const void *pixels)
{
    size_t bpp = glp_bytes_per_pixel(format, type);
    size_t data_bytes = (pixels && bpp) ? (size_t)width * height * bpp : 0;
    if (pixels && !bpp)
        fprintf(stderr, "glproxy: glTexSubImage2D unknown fmt 0x%x type 0x%x\n",
                format, type);
    size_t hsz = 4*8 + 8;
    size_t total = hsz + data_bytes;
    char *buf = malloc(total), *p = buf;
    memcpy(p, &target, 4);  p += 4;
    memcpy(p, &level, 4);   p += 4;
    memcpy(p, &xoffset, 4); p += 4;
    memcpy(p, &yoffset, 4); p += 4;
    memcpy(p, &width, 4);   p += 4;
    memcpy(p, &height, 4);  p += 4;
    memcpy(p, &format, 4);  p += 4;
    memcpy(p, &type, 4);    p += 4;
    uint64_t db = data_bytes; memcpy(p, &db, 8); p += 8;
    if (data_bytes) memcpy(p, pixels, data_bytes);
    glp_send_cmd(OP_glTexSubImage2D, 0, buf, total);
    free(buf);
}


static void get_v(uint16_t opcode, GLenum pname, void *out, size_t elem_sz)
{
    char reply[256];
    uint32_t got = glp_call(opcode, &pname, sizeof(pname), reply, sizeof(reply));
    uint32_t count;
    memcpy(&count, reply, 4);
    if (4 + count * elem_sz > got) count = (got >= 4) ? (got - 4) / elem_sz : 0;
    if (count) memcpy(out, reply + 4, count * elem_sz);
}


static int gl_ext_count(void);

void glGetIntegerv(GLenum pname, GLint *data)
{


    if (pname == GL_NUM_EXTENSIONS) {
        if (data) *data = gl_ext_count();
        return;
    }
    get_v(OP_glGetIntegerv, pname, data, sizeof(GLint));
}

void glGetFloatv(GLenum pname, GLfloat *data)
{ get_v(OP_glGetFloatv, pname, data, sizeof(GLfloat)); }

void glGetBooleanv(GLenum pname, GLboolean *data)
{ get_v(OP_glGetBooleanv, pname, data, sizeof(GLboolean)); }


static const char *const gl_ext_allow[] = {

    "GL_OES_EGL_image",
    "GL_OES_EGL_image_external",
    "GL_OES_EGL_image_external_essl3",

    "GL_OES_rgb8_rgba8",
    "GL_OES_depth24",
    "GL_OES_depth_texture",
    "GL_OES_packed_depth_stencil",
    "GL_OES_texture_npot",
    "GL_OES_required_internalformat",
    "GL_OES_element_index_uint",
    "GL_OES_fbo_render_mipmap",
    "GL_OES_standard_derivatives",
    "GL_OES_vertex_half_float",
    "GL_OES_surfaceless_context",
    "GL_OES_texture_float_linear",
    "GL_OES_texture_border_clamp",
    "GL_EXT_texture_border_clamp",
    "GL_OES_vertex_array_object",
    "GL_EXT_texture_format_BGRA8888",
    "GL_EXT_read_format_bgra",
    "GL_EXT_texture_rg",
    "GL_EXT_unpack_subimage",
    "GL_EXT_color_buffer_float",
    "GL_EXT_color_buffer_half_float",
    "GL_EXT_float_blend",
    "GL_EXT_sRGB",
    "GL_EXT_sRGB_write_control",
    "GL_EXT_texture_sRGB_decode",
    "GL_EXT_shader_non_constant_global_initializers",
    "GL_EXT_shadow_samplers",
    "GL_EXT_blend_minmax",
    NULL,
};

static int ext_allowed(const char *tok, size_t len)
{
    for (int i = 0; gl_ext_allow[i]; i++) {
        if (strlen(gl_ext_allow[i]) == len &&
            memcmp(gl_ext_allow[i], tok, len) == 0)
            return 1;
    }
    return 0;
}

static void filter_extensions(char *buf, size_t cap)
{


    char out[8192];
    size_t out_n = 0;
    const char *p = buf;
    while (*p) {
        while (*p == ' ') p++;
        const char *tok = p;
        while (*p && *p != ' ') p++;
        size_t len = (size_t)(p - tok);
        if (len && ext_allowed(tok, len)) {
            if (out_n && out_n + 1 < sizeof(out)) out[out_n++] = ' ';
            if (out_n + len < sizeof(out)) {
                memcpy(out + out_n, tok, len);
                out_n += len;
            }
        }
    }
    if (out_n >= cap) out_n = cap - 1;
    memcpy(buf, out, out_n);
    buf[out_n] = 0;
}

const GLubyte *glGetString(GLenum name)
{


    static struct { GLenum key; char buf[8192]; int set; } cache[8];
    for (int i = 0; i < 8; i++)
        if (cache[i].set && cache[i].key == name)
            return (const GLubyte *)cache[i].buf;
    int slot = -1;
    for (int i = 0; i < 8; i++) if (!cache[i].set) { slot = i; break; }
    if (slot < 0) return NULL;
    char reply[8192];
    uint32_t got = glp_call(OP_glGetString, &name, sizeof(name),
                            reply, sizeof(reply));
    if (got < 4) return NULL;
    uint32_t n;
    memcpy(&n, reply, 4);
    if (n > sizeof(cache[slot].buf) - 1) n = sizeof(cache[slot].buf) - 1;
    memcpy(cache[slot].buf, reply + 4, n);
    cache[slot].buf[n] = 0;
    if (name == GL_EXTENSIONS)
        filter_extensions(cache[slot].buf, sizeof(cache[slot].buf));
    cache[slot].key = name;
    cache[slot].set = 1;
    return (const GLubyte *)cache[slot].buf;
}

static int gl_ext_count(void)
{
    int n = 0;
    while (gl_ext_allow[n]) n++;
    return n;
}


const GLubyte *glGetStringi(GLenum name, GLuint index)
{
    if (name != GL_EXTENSIONS) return NULL;
    int n = gl_ext_count();
    if ((int)index >= n) return NULL;
    return (const GLubyte *)gl_ext_allow[index];
}


void glDrawBuffers(GLsizei n, const GLenum *bufs)
{

    size_t total = 4 + (size_t)(n > 0 ? n : 0) * sizeof(GLenum);
    char *buf = malloc(total);
    memcpy(buf, &n, 4);
    if (n > 0 && bufs) memcpy(buf + 4, bufs, (size_t)n * sizeof(GLenum));
    glp_send_cmd(OP_glDrawBuffers, 0, buf, total);
    free(buf);
}

GLsync glFenceSync(GLenum condition, GLbitfield flags)
{
    struct __attribute__((packed)) { GLenum condition; GLbitfield flags; } args
        = { condition, flags };
    uint64_t handle = 0;
    glp_call(OP_glFenceSync, &args, sizeof(args), &handle, sizeof(handle));
    return (GLsync)(uintptr_t)handle;
}

GLenum glClientWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout)
{
    struct __attribute__((packed)) {
        uint64_t handle; GLbitfield flags; uint32_t pad; uint64_t timeout;
    } args = { (uint64_t)(uintptr_t)sync, flags, 0, timeout };
    GLenum ret = 0;
    glp_call(OP_glClientWaitSync, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout)
{
    struct __attribute__((packed)) {
        uint64_t handle; GLbitfield flags; uint32_t pad; uint64_t timeout;
    } args = { (uint64_t)(uintptr_t)sync, flags, 0, timeout };
    glp_send_cmd(OP_glWaitSync, 0, &args, sizeof(args));
}

void glDeleteSync(GLsync sync)
{
    uint64_t handle = (uint64_t)(uintptr_t)sync;
    glp_send_cmd(OP_glDeleteSync, 0, &handle, sizeof(handle));
}

GLboolean glIsSync(GLsync sync)
{
    uint64_t handle = (uint64_t)(uintptr_t)sync;
    GLboolean ret = 0;
    glp_call(OP_glIsSync, &handle, sizeof(handle), &ret, sizeof(ret));
    return ret;
}


struct glp_map { GLenum target; void *ptr; GLsizeiptr length; };
static struct glp_map g_glp_maps[4];

void * glMapBufferRange(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access)
{
    (void)access;
    if (length <= 0) return NULL;
    void *buf = malloc((size_t)length);
    if (!buf) return NULL;

    struct __attribute__((packed)) {
        GLenum target; GLintptr offset; GLsizeiptr length;
    } args = { target, offset, length };
    glp_call(OP_glMapBufferRange, &args, sizeof(args), buf, (uint32_t)length);

    for (int i = 0; i < 4; i++) {
        if (g_glp_maps[i].ptr == NULL) {
            g_glp_maps[i].target = target;
            g_glp_maps[i].ptr    = buf;
            g_glp_maps[i].length = length;
            return buf;
        }
    }

    fprintf(stderr, "glproxy: glMapBufferRange slot table full\n");
    return buf;
}

GLboolean glUnmapBuffer(GLenum target)
{
    for (int i = 0; i < 4; i++) {
        if (g_glp_maps[i].ptr && g_glp_maps[i].target == target) {
            free(g_glp_maps[i].ptr);
            g_glp_maps[i].ptr = NULL;
            g_glp_maps[i].length = 0;
            g_glp_maps[i].target = 0;
            break;
        }
    }

    GLboolean ret = GL_TRUE;
    struct __attribute__((packed)) { GLenum target; } args = { target };
    glp_call(OP_glUnmapBuffer, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}


uint32_t glp_output_w, glp_output_h;

int glp_set_output_dmabuf(int fd, uint32_t width, uint32_t height,
                          uint32_t stride, uint32_t fourcc)
{
    struct __attribute__((packed)) {
        uint32_t width, height, stride, fourcc;
    } args = { width, height, stride, fourcc };
    int32_t rc = -1;
    glp_call_fd(OP_glp_set_output_dmabuf, fd, &args, sizeof(args),
                &rc, sizeof(rc));
    if (rc == 0) { glp_output_w = width; glp_output_h = height; }
    return rc;
}

int glp_present(void)
{
    int32_t rc = -1;
    glp_call(OP_glp_present, NULL, 0, &rc, sizeof(rc));
    return rc;
}

int glp_set_panel_swizzle(int identity)
{
    uint32_t arg = identity ? 1 : 0;
    int32_t  rc  = -1;
    glp_call(OP_glp_set_panel_swizzle, &arg, sizeof(arg), &rc, sizeof(rc));
    return rc;
}


void glBindVertexArrayOES(GLuint array)
{ glBindVertexArray(array); }
void glDeleteVertexArraysOES(GLsizei n, const GLuint *arrays)
{ glDeleteVertexArrays(n, arrays); }
void glGenVertexArraysOES(GLsizei n, GLuint *arrays)
{ glGenVertexArrays(n, arrays); }
GLboolean glIsVertexArrayOES(GLuint array)
{ return glIsVertexArray(array); }
