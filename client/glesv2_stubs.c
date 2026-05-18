
#define GL_GLEXT_PROTOTYPES
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include <string.h>
#include <stdlib.h>
#include <alloca.h>
#include <stdint.h>
#include "glproxy_proto.h"
#include "transport.h"

void glActiveTexture(GLenum texture)
{
    struct {
        GLenum texture;
    } __attribute__((packed)) args;
    args.texture = texture;
    glp_send_cmd(OP_glActiveTexture, 0, &args, sizeof(args));
}

void glAttachShader(GLuint program, GLuint shader)
{
    struct {
        GLuint program;
        GLuint shader;
    } __attribute__((packed)) args;
    args.program = program;
    args.shader = shader;
    glp_send_cmd(OP_glAttachShader, 0, &args, sizeof(args));
}

void glBindFramebuffer(GLenum target, GLuint framebuffer)
{
    struct {
        GLenum target;
        GLuint framebuffer;
    } __attribute__((packed)) args;
    args.target = target;
    args.framebuffer = framebuffer;
    glp_send_cmd(OP_glBindFramebuffer, 0, &args, sizeof(args));
}

void glBindRenderbuffer(GLenum target, GLuint renderbuffer)
{
    struct {
        GLenum target;
        GLuint renderbuffer;
    } __attribute__((packed)) args;
    args.target = target;
    args.renderbuffer = renderbuffer;
    glp_send_cmd(OP_glBindRenderbuffer, 0, &args, sizeof(args));
}

void glBindTexture(GLenum target, GLuint texture)
{
    struct {
        GLenum target;
        GLuint texture;
    } __attribute__((packed)) args;
    args.target = target;
    args.texture = texture;
    glp_send_cmd(OP_glBindTexture, 0, &args, sizeof(args));
}

void glBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
{
    struct {
        GLfloat red;
        GLfloat green;
        GLfloat blue;
        GLfloat alpha;
    } __attribute__((packed)) args;
    args.red = red;
    args.green = green;
    args.blue = blue;
    args.alpha = alpha;
    glp_send_cmd(OP_glBlendColor, 0, &args, sizeof(args));
}

void glBlendEquation(GLenum mode)
{
    struct {
        GLenum mode;
    } __attribute__((packed)) args;
    args.mode = mode;
    glp_send_cmd(OP_glBlendEquation, 0, &args, sizeof(args));
}

void glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha)
{
    struct {
        GLenum modeRGB;
        GLenum modeAlpha;
    } __attribute__((packed)) args;
    args.modeRGB = modeRGB;
    args.modeAlpha = modeAlpha;
    glp_send_cmd(OP_glBlendEquationSeparate, 0, &args, sizeof(args));
}

void glBlendFunc(GLenum sfactor, GLenum dfactor)
{
    struct {
        GLenum sfactor;
        GLenum dfactor;
    } __attribute__((packed)) args;
    args.sfactor = sfactor;
    args.dfactor = dfactor;
    glp_send_cmd(OP_glBlendFunc, 0, &args, sizeof(args));
}

void glBlendFuncSeparate(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha)
{
    struct {
        GLenum sfactorRGB;
        GLenum dfactorRGB;
        GLenum sfactorAlpha;
        GLenum dfactorAlpha;
    } __attribute__((packed)) args;
    args.sfactorRGB = sfactorRGB;
    args.dfactorRGB = dfactorRGB;
    args.sfactorAlpha = sfactorAlpha;
    args.dfactorAlpha = dfactorAlpha;
    glp_send_cmd(OP_glBlendFuncSeparate, 0, &args, sizeof(args));
}

GLenum glCheckFramebufferStatus(GLenum target)
{
    struct {
        GLenum target;
    } __attribute__((packed)) args;
    args.target = target;
    GLenum ret = 0;
    glp_call(OP_glCheckFramebufferStatus, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glClear(GLbitfield mask)
{
    struct {
        GLbitfield mask;
    } __attribute__((packed)) args;
    args.mask = mask;
    glp_send_cmd(OP_glClear, 0, &args, sizeof(args));
}

void glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
{
    struct {
        GLfloat red;
        GLfloat green;
        GLfloat blue;
        GLfloat alpha;
    } __attribute__((packed)) args;
    args.red = red;
    args.green = green;
    args.blue = blue;
    args.alpha = alpha;
    glp_send_cmd(OP_glClearColor, 0, &args, sizeof(args));
}

void glClearDepthf(GLfloat d)
{
    struct {
        GLfloat d;
    } __attribute__((packed)) args;
    args.d = d;
    glp_send_cmd(OP_glClearDepthf, 0, &args, sizeof(args));
}

void glClearStencil(GLint s)
{
    struct {
        GLint s;
    } __attribute__((packed)) args;
    args.s = s;
    glp_send_cmd(OP_glClearStencil, 0, &args, sizeof(args));
}

void glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)
{
    struct {
        GLboolean red;
        GLboolean green;
        GLboolean blue;
        GLboolean alpha;
    } __attribute__((packed)) args;
    args.red = red;
    args.green = green;
    args.blue = blue;
    args.alpha = alpha;
    glp_send_cmd(OP_glColorMask, 0, &args, sizeof(args));
}

void glCompileShader(GLuint shader)
{
    struct {
        GLuint shader;
    } __attribute__((packed)) args;
    args.shader = shader;
    glp_send_cmd(OP_glCompileShader, 0, &args, sizeof(args));
}

void glCompressedTexImage2D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void * data)
{
    (void)target;
    (void)level;
    (void)internalformat;
    (void)width;
    (void)height;
    (void)border;
    (void)imageSize;
    (void)data;
    glp_not_implemented("glCompressedTexImage2D");
}

void glCompressedTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void * data)
{
    (void)target;
    (void)level;
    (void)xoffset;
    (void)yoffset;
    (void)width;
    (void)height;
    (void)format;
    (void)imageSize;
    (void)data;
    glp_not_implemented("glCompressedTexSubImage2D");
}

void glCopyTexImage2D(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border)
{
    struct {
        GLenum target;
        GLint level;
        GLenum internalformat;
        GLint x;
        GLint y;
        GLsizei width;
        GLsizei height;
        GLint border;
    } __attribute__((packed)) args;
    args.target = target;
    args.level = level;
    args.internalformat = internalformat;
    args.x = x;
    args.y = y;
    args.width = width;
    args.height = height;
    args.border = border;
    glp_send_cmd(OP_glCopyTexImage2D, 0, &args, sizeof(args));
}

void glCopyTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height)
{
    struct {
        GLenum target;
        GLint level;
        GLint xoffset;
        GLint yoffset;
        GLint x;
        GLint y;
        GLsizei width;
        GLsizei height;
    } __attribute__((packed)) args;
    args.target = target;
    args.level = level;
    args.xoffset = xoffset;
    args.yoffset = yoffset;
    args.x = x;
    args.y = y;
    args.width = width;
    args.height = height;
    glp_send_cmd(OP_glCopyTexSubImage2D, 0, &args, sizeof(args));
}

GLuint glCreateProgram(void)
{
    struct {
    } __attribute__((packed)) args;
    GLuint ret = 0;
    glp_call(OP_glCreateProgram, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

GLuint glCreateShader(GLenum type)
{
    struct {
        GLenum type;
    } __attribute__((packed)) args;
    args.type = type;
    GLuint ret = 0;
    glp_call(OP_glCreateShader, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glCullFace(GLenum mode)
{
    struct {
        GLenum mode;
    } __attribute__((packed)) args;
    args.mode = mode;
    glp_send_cmd(OP_glCullFace, 0, &args, sizeof(args));
}

void glDeleteBuffers(GLsizei n, const GLuint * buffers)
{
    uint32_t bytes = sizeof(GLsizei) + n * sizeof(GLuint);
    char *buf = alloca(bytes);
    *(GLsizei *)buf = n;
    if (n > 0) memcpy(buf + sizeof(GLsizei), buffers, n * sizeof(GLuint));
    glp_send_cmd(OP_glDeleteBuffers, 0, buf, bytes);
}

void glDeleteFramebuffers(GLsizei n, const GLuint * framebuffers)
{
    uint32_t bytes = sizeof(GLsizei) + n * sizeof(GLuint);
    char *buf = alloca(bytes);
    *(GLsizei *)buf = n;
    if (n > 0) memcpy(buf + sizeof(GLsizei), framebuffers, n * sizeof(GLuint));
    glp_send_cmd(OP_glDeleteFramebuffers, 0, buf, bytes);
}

void glDeleteProgram(GLuint program)
{
    struct {
        GLuint program;
    } __attribute__((packed)) args;
    args.program = program;
    glp_send_cmd(OP_glDeleteProgram, 0, &args, sizeof(args));
}

void glDeleteRenderbuffers(GLsizei n, const GLuint * renderbuffers)
{
    uint32_t bytes = sizeof(GLsizei) + n * sizeof(GLuint);
    char *buf = alloca(bytes);
    *(GLsizei *)buf = n;
    if (n > 0) memcpy(buf + sizeof(GLsizei), renderbuffers, n * sizeof(GLuint));
    glp_send_cmd(OP_glDeleteRenderbuffers, 0, buf, bytes);
}

void glDeleteShader(GLuint shader)
{
    struct {
        GLuint shader;
    } __attribute__((packed)) args;
    args.shader = shader;
    glp_send_cmd(OP_glDeleteShader, 0, &args, sizeof(args));
}

void glDeleteTextures(GLsizei n, const GLuint * textures)
{
    uint32_t bytes = sizeof(GLsizei) + n * sizeof(GLuint);
    char *buf = alloca(bytes);
    *(GLsizei *)buf = n;
    if (n > 0) memcpy(buf + sizeof(GLsizei), textures, n * sizeof(GLuint));
    glp_send_cmd(OP_glDeleteTextures, 0, buf, bytes);
}

void glDepthFunc(GLenum func)
{
    struct {
        GLenum func;
    } __attribute__((packed)) args;
    args.func = func;
    glp_send_cmd(OP_glDepthFunc, 0, &args, sizeof(args));
}

void glDepthMask(GLboolean flag)
{
    struct {
        GLboolean flag;
    } __attribute__((packed)) args;
    args.flag = flag;
    glp_send_cmd(OP_glDepthMask, 0, &args, sizeof(args));
}

void glDepthRangef(GLfloat n, GLfloat f)
{
    struct {
        GLfloat n;
        GLfloat f;
    } __attribute__((packed)) args;
    args.n = n;
    args.f = f;
    glp_send_cmd(OP_glDepthRangef, 0, &args, sizeof(args));
}

void glDetachShader(GLuint program, GLuint shader)
{
    struct {
        GLuint program;
        GLuint shader;
    } __attribute__((packed)) args;
    args.program = program;
    args.shader = shader;
    glp_send_cmd(OP_glDetachShader, 0, &args, sizeof(args));
}

void glDisable(GLenum cap)
{
    struct {
        GLenum cap;
    } __attribute__((packed)) args;
    args.cap = cap;
    glp_send_cmd(OP_glDisable, 0, &args, sizeof(args));
}

void glEnable(GLenum cap)
{
    struct {
        GLenum cap;
    } __attribute__((packed)) args;
    args.cap = cap;
    glp_send_cmd(OP_glEnable, 0, &args, sizeof(args));
}

void glFinish(void)
{
    struct {
    } __attribute__((packed)) args;
    glp_send_cmd(OP_glFinish, 0, &args, sizeof(args));
}

void glFlush(void)
{
    struct {
    } __attribute__((packed)) args;
    glp_send_cmd(OP_glFlush, 0, &args, sizeof(args));
}

void glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer)
{
    struct {
        GLenum target;
        GLenum attachment;
        GLenum renderbuffertarget;
        GLuint renderbuffer;
    } __attribute__((packed)) args;
    args.target = target;
    args.attachment = attachment;
    args.renderbuffertarget = renderbuffertarget;
    args.renderbuffer = renderbuffer;
    glp_send_cmd(OP_glFramebufferRenderbuffer, 0, &args, sizeof(args));
}

void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
{
    struct {
        GLenum target;
        GLenum attachment;
        GLenum textarget;
        GLuint texture;
        GLint level;
    } __attribute__((packed)) args;
    args.target = target;
    args.attachment = attachment;
    args.textarget = textarget;
    args.texture = texture;
    args.level = level;
    glp_send_cmd(OP_glFramebufferTexture2D, 0, &args, sizeof(args));
}

void glFrontFace(GLenum mode)
{
    struct {
        GLenum mode;
    } __attribute__((packed)) args;
    args.mode = mode;
    glp_send_cmd(OP_glFrontFace, 0, &args, sizeof(args));
}

void glGenBuffers(GLsizei n, GLuint * buffers)
{
    struct { GLsizei n; } __attribute__((packed)) args;
    args.n = n;
    glp_call(OP_glGenBuffers, &args, sizeof(args), buffers, n * sizeof(GLuint));
}

void glGenerateMipmap(GLenum target)
{
    struct {
        GLenum target;
    } __attribute__((packed)) args;
    args.target = target;
    glp_send_cmd(OP_glGenerateMipmap, 0, &args, sizeof(args));
}

void glGenFramebuffers(GLsizei n, GLuint * framebuffers)
{
    struct { GLsizei n; } __attribute__((packed)) args;
    args.n = n;
    glp_call(OP_glGenFramebuffers, &args, sizeof(args), framebuffers, n * sizeof(GLuint));
}

void glGenRenderbuffers(GLsizei n, GLuint * renderbuffers)
{
    struct { GLsizei n; } __attribute__((packed)) args;
    args.n = n;
    glp_call(OP_glGenRenderbuffers, &args, sizeof(args), renderbuffers, n * sizeof(GLuint));
}

void glGenTextures(GLsizei n, GLuint * textures)
{
    struct { GLsizei n; } __attribute__((packed)) args;
    args.n = n;
    glp_call(OP_glGenTextures, &args, sizeof(args), textures, n * sizeof(GLuint));
}

void glGetActiveAttrib(GLuint program, GLuint index, GLsizei bufSize, GLsizei * length, GLint * size, GLenum * type, GLchar * name)
{
    (void)program;
    (void)index;
    (void)bufSize;
    (void)length;
    (void)size;
    (void)type;
    (void)name;
    glp_not_implemented("glGetActiveAttrib");
}

void glGetActiveUniform(GLuint program, GLuint index, GLsizei bufSize, GLsizei * length, GLint * size, GLenum * type, GLchar * name)
{
    (void)program;
    (void)index;
    (void)bufSize;
    (void)length;
    (void)size;
    (void)type;
    (void)name;
    glp_not_implemented("glGetActiveUniform");
}

void glGetAttachedShaders(GLuint program, GLsizei maxCount, GLsizei * count, GLuint * shaders)
{
    (void)program;
    (void)maxCount;
    (void)count;
    (void)shaders;
    glp_not_implemented("glGetAttachedShaders");
}

void glGetBufferParameteriv(GLenum target, GLenum pname, GLint * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetBufferParameteriv");
}

GLenum glGetError(void)
{
    struct {
    } __attribute__((packed)) args;
    GLenum ret = 0;
    glp_call(OP_glGetError, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glGetFramebufferAttachmentParameteriv(GLenum target, GLenum attachment, GLenum pname, GLint * params)
{
    struct {
        GLenum target;
        GLenum attachment;
        GLenum pname;
    } __attribute__((packed)) args;
    args.target = target;
    args.attachment = attachment;
    args.pname = pname;
    glp_call(OP_glGetFramebufferAttachmentParameteriv, &args, sizeof(args), params, sizeof(GLint));
}

void glGetProgramiv(GLuint program, GLenum pname, GLint * params)
{
    struct {
        GLuint program;
        GLenum pname;
    } __attribute__((packed)) args;
    args.program = program;
    args.pname = pname;
    glp_call(OP_glGetProgramiv, &args, sizeof(args), params, sizeof(GLint));
}

void glGetRenderbufferParameteriv(GLenum target, GLenum pname, GLint * params)
{
    struct {
        GLenum target;
        GLenum pname;
    } __attribute__((packed)) args;
    args.target = target;
    args.pname = pname;
    glp_call(OP_glGetRenderbufferParameteriv, &args, sizeof(args), params, sizeof(GLint));
}

void glGetShaderiv(GLuint shader, GLenum pname, GLint * params)
{
    struct {
        GLuint shader;
        GLenum pname;
    } __attribute__((packed)) args;
    args.shader = shader;
    args.pname = pname;
    glp_call(OP_glGetShaderiv, &args, sizeof(args), params, sizeof(GLint));
}

void glGetShaderPrecisionFormat(GLenum shadertype, GLenum precisiontype, GLint * range, GLint * precision)
{
    (void)shadertype;
    (void)precisiontype;
    (void)range;
    (void)precision;
    glp_not_implemented("glGetShaderPrecisionFormat");
}

void glGetShaderSource(GLuint shader, GLsizei bufSize, GLsizei * length, GLchar * source)
{
    (void)shader;
    (void)bufSize;
    (void)length;
    (void)source;
    glp_not_implemented("glGetShaderSource");
}

void glGetTexParameterfv(GLenum target, GLenum pname, GLfloat * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetTexParameterfv");
}

void glGetTexParameteriv(GLenum target, GLenum pname, GLint * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetTexParameteriv");
}

void glGetUniformfv(GLuint program, GLint location, GLfloat * params)
{
    (void)program;
    (void)location;
    (void)params;
    glp_not_implemented("glGetUniformfv");
}

void glGetUniformiv(GLuint program, GLint location, GLint * params)
{
    (void)program;
    (void)location;
    (void)params;
    glp_not_implemented("glGetUniformiv");
}

void glGetVertexAttribfv(GLuint index, GLenum pname, GLfloat * params)
{
    (void)index;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetVertexAttribfv");
}

void glGetVertexAttribiv(GLuint index, GLenum pname, GLint * params)
{
    (void)index;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetVertexAttribiv");
}

void glGetVertexAttribPointerv(GLuint index, GLenum pname, void ** pointer)
{
    (void)index;
    (void)pname;
    (void)pointer;
    glp_not_implemented("glGetVertexAttribPointerv");
}

void glHint(GLenum target, GLenum mode)
{
    struct {
        GLenum target;
        GLenum mode;
    } __attribute__((packed)) args;
    args.target = target;
    args.mode = mode;
    glp_send_cmd(OP_glHint, 0, &args, sizeof(args));
}

GLboolean glIsBuffer(GLuint buffer)
{
    struct {
        GLuint buffer;
    } __attribute__((packed)) args;
    args.buffer = buffer;
    GLboolean ret = 0;
    glp_call(OP_glIsBuffer, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

GLboolean glIsEnabled(GLenum cap)
{
    struct {
        GLenum cap;
    } __attribute__((packed)) args;
    args.cap = cap;
    GLboolean ret = 0;
    glp_call(OP_glIsEnabled, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

GLboolean glIsFramebuffer(GLuint framebuffer)
{
    struct {
        GLuint framebuffer;
    } __attribute__((packed)) args;
    args.framebuffer = framebuffer;
    GLboolean ret = 0;
    glp_call(OP_glIsFramebuffer, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

GLboolean glIsProgram(GLuint program)
{
    struct {
        GLuint program;
    } __attribute__((packed)) args;
    args.program = program;
    GLboolean ret = 0;
    glp_call(OP_glIsProgram, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

GLboolean glIsRenderbuffer(GLuint renderbuffer)
{
    struct {
        GLuint renderbuffer;
    } __attribute__((packed)) args;
    args.renderbuffer = renderbuffer;
    GLboolean ret = 0;
    glp_call(OP_glIsRenderbuffer, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

GLboolean glIsShader(GLuint shader)
{
    struct {
        GLuint shader;
    } __attribute__((packed)) args;
    args.shader = shader;
    GLboolean ret = 0;
    glp_call(OP_glIsShader, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

GLboolean glIsTexture(GLuint texture)
{
    struct {
        GLuint texture;
    } __attribute__((packed)) args;
    args.texture = texture;
    GLboolean ret = 0;
    glp_call(OP_glIsTexture, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glLineWidth(GLfloat width)
{
    struct {
        GLfloat width;
    } __attribute__((packed)) args;
    args.width = width;
    glp_send_cmd(OP_glLineWidth, 0, &args, sizeof(args));
}

void glLinkProgram(GLuint program)
{
    struct {
        GLuint program;
    } __attribute__((packed)) args;
    args.program = program;
    glp_send_cmd(OP_glLinkProgram, 0, &args, sizeof(args));
}

void glPixelStorei(GLenum pname, GLint param)
{
    struct {
        GLenum pname;
        GLint param;
    } __attribute__((packed)) args;
    args.pname = pname;
    args.param = param;
    glp_send_cmd(OP_glPixelStorei, 0, &args, sizeof(args));
}

void glPolygonOffset(GLfloat factor, GLfloat units)
{
    struct {
        GLfloat factor;
        GLfloat units;
    } __attribute__((packed)) args;
    args.factor = factor;
    args.units = units;
    glp_send_cmd(OP_glPolygonOffset, 0, &args, sizeof(args));
}

void glReleaseShaderCompiler(void)
{
    struct {
    } __attribute__((packed)) args;
    glp_send_cmd(OP_glReleaseShaderCompiler, 0, &args, sizeof(args));
}

void glRenderbufferStorage(GLenum target, GLenum internalformat, GLsizei width, GLsizei height)
{
    struct {
        GLenum target;
        GLenum internalformat;
        GLsizei width;
        GLsizei height;
    } __attribute__((packed)) args;
    args.target = target;
    args.internalformat = internalformat;
    args.width = width;
    args.height = height;
    glp_send_cmd(OP_glRenderbufferStorage, 0, &args, sizeof(args));
}

void glSampleCoverage(GLfloat value, GLboolean invert)
{
    struct {
        GLfloat value;
        GLboolean invert;
    } __attribute__((packed)) args;
    args.value = value;
    args.invert = invert;
    glp_send_cmd(OP_glSampleCoverage, 0, &args, sizeof(args));
}

void glScissor(GLint x, GLint y, GLsizei width, GLsizei height)
{
    struct {
        GLint x;
        GLint y;
        GLsizei width;
        GLsizei height;
    } __attribute__((packed)) args;
    args.x = x;
    args.y = y;
    args.width = width;
    args.height = height;
    glp_send_cmd(OP_glScissor, 0, &args, sizeof(args));
}

void glShaderBinary(GLsizei count, const GLuint * shaders, GLenum binaryFormat, const void * binary, GLsizei length)
{
    (void)count;
    (void)shaders;
    (void)binaryFormat;
    (void)binary;
    (void)length;
    glp_not_implemented("glShaderBinary");
}

void glStencilFunc(GLenum func, GLint ref, GLuint mask)
{
    struct {
        GLenum func;
        GLint ref;
        GLuint mask;
    } __attribute__((packed)) args;
    args.func = func;
    args.ref = ref;
    args.mask = mask;
    glp_send_cmd(OP_glStencilFunc, 0, &args, sizeof(args));
}

void glStencilFuncSeparate(GLenum face, GLenum func, GLint ref, GLuint mask)
{
    struct {
        GLenum face;
        GLenum func;
        GLint ref;
        GLuint mask;
    } __attribute__((packed)) args;
    args.face = face;
    args.func = func;
    args.ref = ref;
    args.mask = mask;
    glp_send_cmd(OP_glStencilFuncSeparate, 0, &args, sizeof(args));
}

void glStencilMask(GLuint mask)
{
    struct {
        GLuint mask;
    } __attribute__((packed)) args;
    args.mask = mask;
    glp_send_cmd(OP_glStencilMask, 0, &args, sizeof(args));
}

void glStencilMaskSeparate(GLenum face, GLuint mask)
{
    struct {
        GLenum face;
        GLuint mask;
    } __attribute__((packed)) args;
    args.face = face;
    args.mask = mask;
    glp_send_cmd(OP_glStencilMaskSeparate, 0, &args, sizeof(args));
}

void glStencilOp(GLenum fail, GLenum zfail, GLenum zpass)
{
    struct {
        GLenum fail;
        GLenum zfail;
        GLenum zpass;
    } __attribute__((packed)) args;
    args.fail = fail;
    args.zfail = zfail;
    args.zpass = zpass;
    glp_send_cmd(OP_glStencilOp, 0, &args, sizeof(args));
}

void glStencilOpSeparate(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass)
{
    struct {
        GLenum face;
        GLenum sfail;
        GLenum dpfail;
        GLenum dppass;
    } __attribute__((packed)) args;
    args.face = face;
    args.sfail = sfail;
    args.dpfail = dpfail;
    args.dppass = dppass;
    glp_send_cmd(OP_glStencilOpSeparate, 0, &args, sizeof(args));
}

void glTexParameterf(GLenum target, GLenum pname, GLfloat param)
{
    struct {
        GLenum target;
        GLenum pname;
        GLfloat param;
    } __attribute__((packed)) args;
    args.target = target;
    args.pname = pname;
    args.param = param;
    glp_send_cmd(OP_glTexParameterf, 0, &args, sizeof(args));
}

void glTexParameterfv(GLenum target, GLenum pname, const GLfloat * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glTexParameterfv");
}

void glTexParameteri(GLenum target, GLenum pname, GLint param)
{
    struct {
        GLenum target;
        GLenum pname;
        GLint param;
    } __attribute__((packed)) args;
    args.target = target;
    args.pname = pname;
    args.param = param;
    glp_send_cmd(OP_glTexParameteri, 0, &args, sizeof(args));
}

void glTexParameteriv(GLenum target, GLenum pname, const GLint * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glTexParameteriv");
}

void glUniform1f(GLint location, GLfloat v0)
{
    struct {
        GLint location;
        GLfloat v0;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    glp_send_cmd(OP_glUniform1f, 0, &args, sizeof(args));
}

void glUniform1i(GLint location, GLint v0)
{
    struct {
        GLint location;
        GLint v0;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    glp_send_cmd(OP_glUniform1i, 0, &args, sizeof(args));
}

void glUniform2f(GLint location, GLfloat v0, GLfloat v1)
{
    struct {
        GLint location;
        GLfloat v0;
        GLfloat v1;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    glp_send_cmd(OP_glUniform2f, 0, &args, sizeof(args));
}

void glUniform2i(GLint location, GLint v0, GLint v1)
{
    struct {
        GLint location;
        GLint v0;
        GLint v1;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    glp_send_cmd(OP_glUniform2i, 0, &args, sizeof(args));
}

void glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2)
{
    struct {
        GLint location;
        GLfloat v0;
        GLfloat v1;
        GLfloat v2;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    glp_send_cmd(OP_glUniform3f, 0, &args, sizeof(args));
}

void glUniform3i(GLint location, GLint v0, GLint v1, GLint v2)
{
    struct {
        GLint location;
        GLint v0;
        GLint v1;
        GLint v2;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    glp_send_cmd(OP_glUniform3i, 0, &args, sizeof(args));
}

void glUniform4f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)
{
    struct {
        GLint location;
        GLfloat v0;
        GLfloat v1;
        GLfloat v2;
        GLfloat v3;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    args.v3 = v3;
    glp_send_cmd(OP_glUniform4f, 0, &args, sizeof(args));
}

void glUniform4i(GLint location, GLint v0, GLint v1, GLint v2, GLint v3)
{
    struct {
        GLint location;
        GLint v0;
        GLint v1;
        GLint v2;
        GLint v3;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    args.v3 = v3;
    glp_send_cmd(OP_glUniform4i, 0, &args, sizeof(args));
}

void glUseProgram(GLuint program)
{
    struct {
        GLuint program;
    } __attribute__((packed)) args;
    args.program = program;
    glp_send_cmd(OP_glUseProgram, 0, &args, sizeof(args));
}

void glValidateProgram(GLuint program)
{
    struct {
        GLuint program;
    } __attribute__((packed)) args;
    args.program = program;
    glp_send_cmd(OP_glValidateProgram, 0, &args, sizeof(args));
}

void glVertexAttrib1f(GLuint index, GLfloat x)
{
    struct {
        GLuint index;
        GLfloat x;
    } __attribute__((packed)) args;
    args.index = index;
    args.x = x;
    glp_send_cmd(OP_glVertexAttrib1f, 0, &args, sizeof(args));
}

void glVertexAttrib1fv(GLuint index, const GLfloat * v)
{
    (void)index;
    (void)v;
    glp_not_implemented("glVertexAttrib1fv");
}

void glVertexAttrib2f(GLuint index, GLfloat x, GLfloat y)
{
    struct {
        GLuint index;
        GLfloat x;
        GLfloat y;
    } __attribute__((packed)) args;
    args.index = index;
    args.x = x;
    args.y = y;
    glp_send_cmd(OP_glVertexAttrib2f, 0, &args, sizeof(args));
}

void glVertexAttrib2fv(GLuint index, const GLfloat * v)
{
    (void)index;
    (void)v;
    glp_not_implemented("glVertexAttrib2fv");
}

void glVertexAttrib3f(GLuint index, GLfloat x, GLfloat y, GLfloat z)
{
    struct {
        GLuint index;
        GLfloat x;
        GLfloat y;
        GLfloat z;
    } __attribute__((packed)) args;
    args.index = index;
    args.x = x;
    args.y = y;
    args.z = z;
    glp_send_cmd(OP_glVertexAttrib3f, 0, &args, sizeof(args));
}

void glVertexAttrib3fv(GLuint index, const GLfloat * v)
{
    (void)index;
    (void)v;
    glp_not_implemented("glVertexAttrib3fv");
}

void glVertexAttrib4f(GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w)
{
    struct {
        GLuint index;
        GLfloat x;
        GLfloat y;
        GLfloat z;
        GLfloat w;
    } __attribute__((packed)) args;
    args.index = index;
    args.x = x;
    args.y = y;
    args.z = z;
    args.w = w;
    glp_send_cmd(OP_glVertexAttrib4f, 0, &args, sizeof(args));
}

void glVertexAttrib4fv(GLuint index, const GLfloat * v)
{
    (void)index;
    (void)v;
    glp_not_implemented("glVertexAttrib4fv");
}

void glViewport(GLint x, GLint y, GLsizei width, GLsizei height)
{
    struct {
        GLint x;
        GLint y;
        GLsizei width;
        GLsizei height;
    } __attribute__((packed)) args;
    args.x = x;
    args.y = y;
    args.width = width;
    args.height = height;
    glp_send_cmd(OP_glViewport, 0, &args, sizeof(args));
}

void glReadBuffer(GLenum src)
{
    struct {
        GLenum src;
    } __attribute__((packed)) args;
    args.src = src;
    glp_send_cmd(OP_glReadBuffer, 0, &args, sizeof(args));
}

void glDrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void * indices)
{
    (void)mode;
    (void)start;
    (void)end;
    (void)count;
    (void)type;
    (void)indices;
    glp_not_implemented("glDrawRangeElements");
}

void glTexImage3D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void * pixels)
{
    (void)target;
    (void)level;
    (void)internalformat;
    (void)width;
    (void)height;
    (void)depth;
    (void)border;
    (void)format;
    (void)type;
    (void)pixels;
    glp_not_implemented("glTexImage3D");
}

void glTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void * pixels)
{
    (void)target;
    (void)level;
    (void)xoffset;
    (void)yoffset;
    (void)zoffset;
    (void)width;
    (void)height;
    (void)depth;
    (void)format;
    (void)type;
    (void)pixels;
    glp_not_implemented("glTexSubImage3D");
}

void glCopyTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height)
{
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
    } __attribute__((packed)) args;
    args.target = target;
    args.level = level;
    args.xoffset = xoffset;
    args.yoffset = yoffset;
    args.zoffset = zoffset;
    args.x = x;
    args.y = y;
    args.width = width;
    args.height = height;
    glp_send_cmd(OP_glCopyTexSubImage3D, 0, &args, sizeof(args));
}

void glCompressedTexImage3D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const void * data)
{
    (void)target;
    (void)level;
    (void)internalformat;
    (void)width;
    (void)height;
    (void)depth;
    (void)border;
    (void)imageSize;
    (void)data;
    glp_not_implemented("glCompressedTexImage3D");
}

void glCompressedTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const void * data)
{
    (void)target;
    (void)level;
    (void)xoffset;
    (void)yoffset;
    (void)zoffset;
    (void)width;
    (void)height;
    (void)depth;
    (void)format;
    (void)imageSize;
    (void)data;
    glp_not_implemented("glCompressedTexSubImage3D");
}

void glGenQueries(GLsizei n, GLuint * ids)
{
    struct { GLsizei n; } __attribute__((packed)) args;
    args.n = n;
    glp_call(OP_glGenQueries, &args, sizeof(args), ids, n * sizeof(GLuint));
}

void glDeleteQueries(GLsizei n, const GLuint * ids)
{
    uint32_t bytes = sizeof(GLsizei) + n * sizeof(GLuint);
    char *buf = alloca(bytes);
    *(GLsizei *)buf = n;
    if (n > 0) memcpy(buf + sizeof(GLsizei), ids, n * sizeof(GLuint));
    glp_send_cmd(OP_glDeleteQueries, 0, buf, bytes);
}

GLboolean glIsQuery(GLuint id)
{
    struct {
        GLuint id;
    } __attribute__((packed)) args;
    args.id = id;
    GLboolean ret = 0;
    glp_call(OP_glIsQuery, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glBeginQuery(GLenum target, GLuint id)
{
    struct {
        GLenum target;
        GLuint id;
    } __attribute__((packed)) args;
    args.target = target;
    args.id = id;
    glp_send_cmd(OP_glBeginQuery, 0, &args, sizeof(args));
}

void glEndQuery(GLenum target)
{
    struct {
        GLenum target;
    } __attribute__((packed)) args;
    args.target = target;
    glp_send_cmd(OP_glEndQuery, 0, &args, sizeof(args));
}

void glGetQueryiv(GLenum target, GLenum pname, GLint * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetQueryiv");
}

void glGetQueryObjectuiv(GLuint id, GLenum pname, GLuint * params)
{
    (void)id;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetQueryObjectuiv");
}

void glGetBufferPointerv(GLenum target, GLenum pname, void ** params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetBufferPointerv");
}

void glUniformMatrix2x3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glUniformMatrix2x3fv");
}

void glUniformMatrix3x2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glUniformMatrix3x2fv");
}

void glUniformMatrix2x4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glUniformMatrix2x4fv");
}

void glUniformMatrix4x2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glUniformMatrix4x2fv");
}

void glUniformMatrix3x4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glUniformMatrix3x4fv");
}

void glUniformMatrix4x3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glUniformMatrix4x3fv");
}

void glBlitFramebuffer(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter)
{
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
    } __attribute__((packed)) args;
    args.srcX0 = srcX0;
    args.srcY0 = srcY0;
    args.srcX1 = srcX1;
    args.srcY1 = srcY1;
    args.dstX0 = dstX0;
    args.dstY0 = dstY0;
    args.dstX1 = dstX1;
    args.dstY1 = dstY1;
    args.mask = mask;
    args.filter = filter;
    glp_send_cmd(OP_glBlitFramebuffer, 0, &args, sizeof(args));
}

void glRenderbufferStorageMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height)
{
    struct {
        GLenum target;
        GLsizei samples;
        GLenum internalformat;
        GLsizei width;
        GLsizei height;
    } __attribute__((packed)) args;
    args.target = target;
    args.samples = samples;
    args.internalformat = internalformat;
    args.width = width;
    args.height = height;
    glp_send_cmd(OP_glRenderbufferStorageMultisample, 0, &args, sizeof(args));
}

void glFramebufferTextureLayer(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer)
{
    struct {
        GLenum target;
        GLenum attachment;
        GLuint texture;
        GLint level;
        GLint layer;
    } __attribute__((packed)) args;
    args.target = target;
    args.attachment = attachment;
    args.texture = texture;
    args.level = level;
    args.layer = layer;
    glp_send_cmd(OP_glFramebufferTextureLayer, 0, &args, sizeof(args));
}

void glFlushMappedBufferRange(GLenum target, GLintptr offset, GLsizeiptr length)
{
    struct {
        GLenum target;
        GLintptr offset;
        GLsizeiptr length;
    } __attribute__((packed)) args;
    args.target = target;
    args.offset = offset;
    args.length = length;
    glp_send_cmd(OP_glFlushMappedBufferRange, 0, &args, sizeof(args));
}

void glBindVertexArray(GLuint array)
{
    struct {
        GLuint array;
    } __attribute__((packed)) args;
    args.array = array;
    glp_send_cmd(OP_glBindVertexArray, 0, &args, sizeof(args));
}

void glDeleteVertexArrays(GLsizei n, const GLuint * arrays)
{
    uint32_t bytes = sizeof(GLsizei) + n * sizeof(GLuint);
    char *buf = alloca(bytes);
    *(GLsizei *)buf = n;
    if (n > 0) memcpy(buf + sizeof(GLsizei), arrays, n * sizeof(GLuint));
    glp_send_cmd(OP_glDeleteVertexArrays, 0, buf, bytes);
}

void glGenVertexArrays(GLsizei n, GLuint * arrays)
{
    struct { GLsizei n; } __attribute__((packed)) args;
    args.n = n;
    glp_call(OP_glGenVertexArrays, &args, sizeof(args), arrays, n * sizeof(GLuint));
}

GLboolean glIsVertexArray(GLuint array)
{
    struct {
        GLuint array;
    } __attribute__((packed)) args;
    args.array = array;
    GLboolean ret = 0;
    glp_call(OP_glIsVertexArray, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glGetIntegeri_v(GLenum target, GLuint index, GLint * data)
{
    (void)target;
    (void)index;
    (void)data;
    glp_not_implemented("glGetIntegeri_v");
}

void glBeginTransformFeedback(GLenum primitiveMode)
{
    struct {
        GLenum primitiveMode;
    } __attribute__((packed)) args;
    args.primitiveMode = primitiveMode;
    glp_send_cmd(OP_glBeginTransformFeedback, 0, &args, sizeof(args));
}

void glEndTransformFeedback(void)
{
    struct {
    } __attribute__((packed)) args;
    glp_send_cmd(OP_glEndTransformFeedback, 0, &args, sizeof(args));
}

void glBindBufferRange(GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size)
{
    struct {
        GLenum target;
        GLuint index;
        GLuint buffer;
        GLintptr offset;
        GLsizeiptr size;
    } __attribute__((packed)) args;
    args.target = target;
    args.index = index;
    args.buffer = buffer;
    args.offset = offset;
    args.size = size;
    glp_send_cmd(OP_glBindBufferRange, 0, &args, sizeof(args));
}

void glBindBufferBase(GLenum target, GLuint index, GLuint buffer)
{
    struct {
        GLenum target;
        GLuint index;
        GLuint buffer;
    } __attribute__((packed)) args;
    args.target = target;
    args.index = index;
    args.buffer = buffer;
    glp_send_cmd(OP_glBindBufferBase, 0, &args, sizeof(args));
}

void glTransformFeedbackVaryings(GLuint program, GLsizei count, const GLchar *const* varyings, GLenum bufferMode)
{
    (void)program;
    (void)count;
    (void)varyings;
    (void)bufferMode;
    glp_not_implemented("glTransformFeedbackVaryings");
}

void glGetTransformFeedbackVarying(GLuint program, GLuint index, GLsizei bufSize, GLsizei * length, GLsizei * size, GLenum * type, GLchar * name)
{
    (void)program;
    (void)index;
    (void)bufSize;
    (void)length;
    (void)size;
    (void)type;
    (void)name;
    glp_not_implemented("glGetTransformFeedbackVarying");
}

void glVertexAttribIPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const void * pointer)
{
    (void)index;
    (void)size;
    (void)type;
    (void)stride;
    (void)pointer;
    glp_not_implemented("glVertexAttribIPointer");
}

void glGetVertexAttribIiv(GLuint index, GLenum pname, GLint * params)
{
    (void)index;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetVertexAttribIiv");
}

void glGetVertexAttribIuiv(GLuint index, GLenum pname, GLuint * params)
{
    (void)index;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetVertexAttribIuiv");
}

void glVertexAttribI4i(GLuint index, GLint x, GLint y, GLint z, GLint w)
{
    struct {
        GLuint index;
        GLint x;
        GLint y;
        GLint z;
        GLint w;
    } __attribute__((packed)) args;
    args.index = index;
    args.x = x;
    args.y = y;
    args.z = z;
    args.w = w;
    glp_send_cmd(OP_glVertexAttribI4i, 0, &args, sizeof(args));
}

void glVertexAttribI4ui(GLuint index, GLuint x, GLuint y, GLuint z, GLuint w)
{
    struct {
        GLuint index;
        GLuint x;
        GLuint y;
        GLuint z;
        GLuint w;
    } __attribute__((packed)) args;
    args.index = index;
    args.x = x;
    args.y = y;
    args.z = z;
    args.w = w;
    glp_send_cmd(OP_glVertexAttribI4ui, 0, &args, sizeof(args));
}

void glVertexAttribI4iv(GLuint index, const GLint * v)
{
    (void)index;
    (void)v;
    glp_not_implemented("glVertexAttribI4iv");
}

void glVertexAttribI4uiv(GLuint index, const GLuint * v)
{
    (void)index;
    (void)v;
    glp_not_implemented("glVertexAttribI4uiv");
}

void glGetUniformuiv(GLuint program, GLint location, GLuint * params)
{
    (void)program;
    (void)location;
    (void)params;
    glp_not_implemented("glGetUniformuiv");
}

GLint glGetFragDataLocation(GLuint program, const GLchar * name)
{
    (void)program;
    (void)name;
    glp_not_implemented("glGetFragDataLocation");
    return (GLint)0;
}

void glUniform1ui(GLint location, GLuint v0)
{
    struct {
        GLint location;
        GLuint v0;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    glp_send_cmd(OP_glUniform1ui, 0, &args, sizeof(args));
}

void glUniform2ui(GLint location, GLuint v0, GLuint v1)
{
    struct {
        GLint location;
        GLuint v0;
        GLuint v1;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    glp_send_cmd(OP_glUniform2ui, 0, &args, sizeof(args));
}

void glUniform3ui(GLint location, GLuint v0, GLuint v1, GLuint v2)
{
    struct {
        GLint location;
        GLuint v0;
        GLuint v1;
        GLuint v2;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    glp_send_cmd(OP_glUniform3ui, 0, &args, sizeof(args));
}

void glUniform4ui(GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3)
{
    struct {
        GLint location;
        GLuint v0;
        GLuint v1;
        GLuint v2;
        GLuint v3;
    } __attribute__((packed)) args;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    args.v3 = v3;
    glp_send_cmd(OP_glUniform4ui, 0, &args, sizeof(args));
}

void glUniform1uiv(GLint location, GLsizei count, const GLuint * value)
{
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glUniform1uiv");
}

void glUniform2uiv(GLint location, GLsizei count, const GLuint * value)
{
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glUniform2uiv");
}

void glUniform3uiv(GLint location, GLsizei count, const GLuint * value)
{
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glUniform3uiv");
}

void glUniform4uiv(GLint location, GLsizei count, const GLuint * value)
{
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glUniform4uiv");
}

void glClearBufferiv(GLenum buffer, GLint drawbuffer, const GLint * value)
{
    (void)buffer;
    (void)drawbuffer;
    (void)value;
    glp_not_implemented("glClearBufferiv");
}

void glClearBufferuiv(GLenum buffer, GLint drawbuffer, const GLuint * value)
{
    (void)buffer;
    (void)drawbuffer;
    (void)value;
    glp_not_implemented("glClearBufferuiv");
}

void glClearBufferfv(GLenum buffer, GLint drawbuffer, const GLfloat * value)
{
    (void)buffer;
    (void)drawbuffer;
    (void)value;
    glp_not_implemented("glClearBufferfv");
}

void glClearBufferfi(GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil)
{
    struct {
        GLenum buffer;
        GLint drawbuffer;
        GLfloat depth;
        GLint stencil;
    } __attribute__((packed)) args;
    args.buffer = buffer;
    args.drawbuffer = drawbuffer;
    args.depth = depth;
    args.stencil = stencil;
    glp_send_cmd(OP_glClearBufferfi, 0, &args, sizeof(args));
}

void glCopyBufferSubData(GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size)
{
    struct {
        GLenum readTarget;
        GLenum writeTarget;
        GLintptr readOffset;
        GLintptr writeOffset;
        GLsizeiptr size;
    } __attribute__((packed)) args;
    args.readTarget = readTarget;
    args.writeTarget = writeTarget;
    args.readOffset = readOffset;
    args.writeOffset = writeOffset;
    args.size = size;
    glp_send_cmd(OP_glCopyBufferSubData, 0, &args, sizeof(args));
}

void glGetUniformIndices(GLuint program, GLsizei uniformCount, const GLchar *const* uniformNames, GLuint * uniformIndices)
{
    (void)program;
    (void)uniformCount;
    (void)uniformNames;
    (void)uniformIndices;
    glp_not_implemented("glGetUniformIndices");
}

void glGetActiveUniformsiv(GLuint program, GLsizei uniformCount, const GLuint * uniformIndices, GLenum pname, GLint * params)
{
    (void)program;
    (void)uniformCount;
    (void)uniformIndices;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetActiveUniformsiv");
}

GLuint glGetUniformBlockIndex(GLuint program, const GLchar * uniformBlockName)
{
    (void)program;
    (void)uniformBlockName;
    glp_not_implemented("glGetUniformBlockIndex");
    return (GLuint)0;
}

void glGetActiveUniformBlockiv(GLuint program, GLuint uniformBlockIndex, GLenum pname, GLint * params)
{
    (void)program;
    (void)uniformBlockIndex;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetActiveUniformBlockiv");
}

void glGetActiveUniformBlockName(GLuint program, GLuint uniformBlockIndex, GLsizei bufSize, GLsizei * length, GLchar * uniformBlockName)
{
    (void)program;
    (void)uniformBlockIndex;
    (void)bufSize;
    (void)length;
    (void)uniformBlockName;
    glp_not_implemented("glGetActiveUniformBlockName");
}

void glUniformBlockBinding(GLuint program, GLuint uniformBlockIndex, GLuint uniformBlockBinding)
{
    struct {
        GLuint program;
        GLuint uniformBlockIndex;
        GLuint uniformBlockBinding;
    } __attribute__((packed)) args;
    args.program = program;
    args.uniformBlockIndex = uniformBlockIndex;
    args.uniformBlockBinding = uniformBlockBinding;
    glp_send_cmd(OP_glUniformBlockBinding, 0, &args, sizeof(args));
}

void glDrawArraysInstanced(GLenum mode, GLint first, GLsizei count, GLsizei instancecount)
{
    struct {
        GLenum mode;
        GLint first;
        GLsizei count;
        GLsizei instancecount;
    } __attribute__((packed)) args;
    args.mode = mode;
    args.first = first;
    args.count = count;
    args.instancecount = instancecount;
    glp_send_cmd(OP_glDrawArraysInstanced, 0, &args, sizeof(args));
}

void glDrawElementsInstanced(GLenum mode, GLsizei count, GLenum type, const void * indices, GLsizei instancecount)
{
    (void)mode;
    (void)count;
    (void)type;
    (void)indices;
    (void)instancecount;
    glp_not_implemented("glDrawElementsInstanced");
}

void glGetInteger64v(GLenum pname, GLint64 * data)
{
    (void)pname;
    (void)data;
    glp_not_implemented("glGetInteger64v");
}

void glGetSynciv(GLsync sync, GLenum pname, GLsizei count, GLsizei * length, GLint * values)
{
    (void)sync;
    (void)pname;
    (void)count;
    (void)length;
    (void)values;
    glp_not_implemented("glGetSynciv");
}

void glGetInteger64i_v(GLenum target, GLuint index, GLint64 * data)
{
    (void)target;
    (void)index;
    (void)data;
    glp_not_implemented("glGetInteger64i_v");
}

void glGetBufferParameteri64v(GLenum target, GLenum pname, GLint64 * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetBufferParameteri64v");
}

void glGenSamplers(GLsizei count, GLuint * samplers)
{
    struct { GLsizei n; } __attribute__((packed)) args;
    args.n = count;
    glp_call(OP_glGenSamplers, &args, sizeof(args), samplers, count * sizeof(GLuint));
}

void glDeleteSamplers(GLsizei count, const GLuint * samplers)
{
    uint32_t bytes = sizeof(GLsizei) + count * sizeof(GLuint);
    char *buf = alloca(bytes);
    *(GLsizei *)buf = count;
    if (count > 0) memcpy(buf + sizeof(GLsizei), samplers, count * sizeof(GLuint));
    glp_send_cmd(OP_glDeleteSamplers, 0, buf, bytes);
}

GLboolean glIsSampler(GLuint sampler)
{
    struct {
        GLuint sampler;
    } __attribute__((packed)) args;
    args.sampler = sampler;
    GLboolean ret = 0;
    glp_call(OP_glIsSampler, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glBindSampler(GLuint unit, GLuint sampler)
{
    struct {
        GLuint unit;
        GLuint sampler;
    } __attribute__((packed)) args;
    args.unit = unit;
    args.sampler = sampler;
    glp_send_cmd(OP_glBindSampler, 0, &args, sizeof(args));
}

void glSamplerParameteri(GLuint sampler, GLenum pname, GLint param)
{
    struct {
        GLuint sampler;
        GLenum pname;
        GLint param;
    } __attribute__((packed)) args;
    args.sampler = sampler;
    args.pname = pname;
    args.param = param;
    glp_send_cmd(OP_glSamplerParameteri, 0, &args, sizeof(args));
}

void glSamplerParameteriv(GLuint sampler, GLenum pname, const GLint * param)
{
    (void)sampler;
    (void)pname;
    (void)param;
    glp_not_implemented("glSamplerParameteriv");
}

void glSamplerParameterf(GLuint sampler, GLenum pname, GLfloat param)
{
    struct {
        GLuint sampler;
        GLenum pname;
        GLfloat param;
    } __attribute__((packed)) args;
    args.sampler = sampler;
    args.pname = pname;
    args.param = param;
    glp_send_cmd(OP_glSamplerParameterf, 0, &args, sizeof(args));
}

void glSamplerParameterfv(GLuint sampler, GLenum pname, const GLfloat * param)
{
    (void)sampler;
    (void)pname;
    (void)param;
    glp_not_implemented("glSamplerParameterfv");
}

void glGetSamplerParameteriv(GLuint sampler, GLenum pname, GLint * params)
{
    (void)sampler;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetSamplerParameteriv");
}

void glGetSamplerParameterfv(GLuint sampler, GLenum pname, GLfloat * params)
{
    (void)sampler;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetSamplerParameterfv");
}

void glVertexAttribDivisor(GLuint index, GLuint divisor)
{
    struct {
        GLuint index;
        GLuint divisor;
    } __attribute__((packed)) args;
    args.index = index;
    args.divisor = divisor;
    glp_send_cmd(OP_glVertexAttribDivisor, 0, &args, sizeof(args));
}

void glBindTransformFeedback(GLenum target, GLuint id)
{
    struct {
        GLenum target;
        GLuint id;
    } __attribute__((packed)) args;
    args.target = target;
    args.id = id;
    glp_send_cmd(OP_glBindTransformFeedback, 0, &args, sizeof(args));
}

void glDeleteTransformFeedbacks(GLsizei n, const GLuint * ids)
{
    uint32_t bytes = sizeof(GLsizei) + n * sizeof(GLuint);
    char *buf = alloca(bytes);
    *(GLsizei *)buf = n;
    if (n > 0) memcpy(buf + sizeof(GLsizei), ids, n * sizeof(GLuint));
    glp_send_cmd(OP_glDeleteTransformFeedbacks, 0, buf, bytes);
}

void glGenTransformFeedbacks(GLsizei n, GLuint * ids)
{
    struct { GLsizei n; } __attribute__((packed)) args;
    args.n = n;
    glp_call(OP_glGenTransformFeedbacks, &args, sizeof(args), ids, n * sizeof(GLuint));
}

GLboolean glIsTransformFeedback(GLuint id)
{
    struct {
        GLuint id;
    } __attribute__((packed)) args;
    args.id = id;
    GLboolean ret = 0;
    glp_call(OP_glIsTransformFeedback, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glPauseTransformFeedback(void)
{
    struct {
    } __attribute__((packed)) args;
    glp_send_cmd(OP_glPauseTransformFeedback, 0, &args, sizeof(args));
}

void glResumeTransformFeedback(void)
{
    struct {
    } __attribute__((packed)) args;
    glp_send_cmd(OP_glResumeTransformFeedback, 0, &args, sizeof(args));
}

void glGetProgramBinary(GLuint program, GLsizei bufSize, GLsizei * length, GLenum * binaryFormat, void * binary)
{
    (void)program;
    (void)bufSize;
    (void)length;
    (void)binaryFormat;
    (void)binary;
    glp_not_implemented("glGetProgramBinary");
}

void glProgramBinary(GLuint program, GLenum binaryFormat, const void * binary, GLsizei length)
{
    (void)program;
    (void)binaryFormat;
    (void)binary;
    (void)length;
    glp_not_implemented("glProgramBinary");
}

void glProgramParameteri(GLuint program, GLenum pname, GLint value)
{
    struct {
        GLuint program;
        GLenum pname;
        GLint value;
    } __attribute__((packed)) args;
    args.program = program;
    args.pname = pname;
    args.value = value;
    glp_send_cmd(OP_glProgramParameteri, 0, &args, sizeof(args));
}

void glInvalidateFramebuffer(GLenum target, GLsizei numAttachments, const GLenum * attachments)
{
    (void)target;
    (void)numAttachments;
    (void)attachments;
    glp_not_implemented("glInvalidateFramebuffer");
}

void glInvalidateSubFramebuffer(GLenum target, GLsizei numAttachments, const GLenum * attachments, GLint x, GLint y, GLsizei width, GLsizei height)
{
    (void)target;
    (void)numAttachments;
    (void)attachments;
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    glp_not_implemented("glInvalidateSubFramebuffer");
}

void glTexStorage2D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)
{
    struct {
        GLenum target;
        GLsizei levels;
        GLenum internalformat;
        GLsizei width;
        GLsizei height;
    } __attribute__((packed)) args;
    args.target = target;
    args.levels = levels;
    args.internalformat = internalformat;
    args.width = width;
    args.height = height;
    glp_send_cmd(OP_glTexStorage2D, 0, &args, sizeof(args));
}

void glTexStorage3D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth)
{
    struct {
        GLenum target;
        GLsizei levels;
        GLenum internalformat;
        GLsizei width;
        GLsizei height;
        GLsizei depth;
    } __attribute__((packed)) args;
    args.target = target;
    args.levels = levels;
    args.internalformat = internalformat;
    args.width = width;
    args.height = height;
    args.depth = depth;
    glp_send_cmd(OP_glTexStorage3D, 0, &args, sizeof(args));
}

void glGetInternalformativ(GLenum target, GLenum internalformat, GLenum pname, GLsizei count, GLint * params)
{
    (void)target;
    (void)internalformat;
    (void)pname;
    (void)count;
    (void)params;
    glp_not_implemented("glGetInternalformativ");
}

void glDispatchCompute(GLuint num_groups_x, GLuint num_groups_y, GLuint num_groups_z)
{
    struct {
        GLuint num_groups_x;
        GLuint num_groups_y;
        GLuint num_groups_z;
    } __attribute__((packed)) args;
    args.num_groups_x = num_groups_x;
    args.num_groups_y = num_groups_y;
    args.num_groups_z = num_groups_z;
    glp_send_cmd(OP_glDispatchCompute, 0, &args, sizeof(args));
}

void glDispatchComputeIndirect(GLintptr indirect)
{
    struct {
        GLintptr indirect;
    } __attribute__((packed)) args;
    args.indirect = indirect;
    glp_send_cmd(OP_glDispatchComputeIndirect, 0, &args, sizeof(args));
}

void glDrawArraysIndirect(GLenum mode, const void * indirect)
{
    (void)mode;
    (void)indirect;
    glp_not_implemented("glDrawArraysIndirect");
}

void glDrawElementsIndirect(GLenum mode, GLenum type, const void * indirect)
{
    (void)mode;
    (void)type;
    (void)indirect;
    glp_not_implemented("glDrawElementsIndirect");
}

void glFramebufferParameteri(GLenum target, GLenum pname, GLint param)
{
    struct {
        GLenum target;
        GLenum pname;
        GLint param;
    } __attribute__((packed)) args;
    args.target = target;
    args.pname = pname;
    args.param = param;
    glp_send_cmd(OP_glFramebufferParameteri, 0, &args, sizeof(args));
}

void glGetFramebufferParameteriv(GLenum target, GLenum pname, GLint * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetFramebufferParameteriv");
}

void glGetProgramInterfaceiv(GLuint program, GLenum programInterface, GLenum pname, GLint * params)
{
    (void)program;
    (void)programInterface;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetProgramInterfaceiv");
}

GLuint glGetProgramResourceIndex(GLuint program, GLenum programInterface, const GLchar * name)
{
    (void)program;
    (void)programInterface;
    (void)name;
    glp_not_implemented("glGetProgramResourceIndex");
    return (GLuint)0;
}

void glGetProgramResourceName(GLuint program, GLenum programInterface, GLuint index, GLsizei bufSize, GLsizei * length, GLchar * name)
{
    (void)program;
    (void)programInterface;
    (void)index;
    (void)bufSize;
    (void)length;
    (void)name;
    glp_not_implemented("glGetProgramResourceName");
}

void glGetProgramResourceiv(GLuint program, GLenum programInterface, GLuint index, GLsizei propCount, const GLenum * props, GLsizei count, GLsizei * length, GLint * params)
{
    (void)program;
    (void)programInterface;
    (void)index;
    (void)propCount;
    (void)props;
    (void)count;
    (void)length;
    (void)params;
    glp_not_implemented("glGetProgramResourceiv");
}

GLint glGetProgramResourceLocation(GLuint program, GLenum programInterface, const GLchar * name)
{
    (void)program;
    (void)programInterface;
    (void)name;
    glp_not_implemented("glGetProgramResourceLocation");
    return (GLint)0;
}

void glUseProgramStages(GLuint pipeline, GLbitfield stages, GLuint program)
{
    struct {
        GLuint pipeline;
        GLbitfield stages;
        GLuint program;
    } __attribute__((packed)) args;
    args.pipeline = pipeline;
    args.stages = stages;
    args.program = program;
    glp_send_cmd(OP_glUseProgramStages, 0, &args, sizeof(args));
}

void glActiveShaderProgram(GLuint pipeline, GLuint program)
{
    struct {
        GLuint pipeline;
        GLuint program;
    } __attribute__((packed)) args;
    args.pipeline = pipeline;
    args.program = program;
    glp_send_cmd(OP_glActiveShaderProgram, 0, &args, sizeof(args));
}

GLuint glCreateShaderProgramv(GLenum type, GLsizei count, const GLchar *const* strings)
{
    (void)type;
    (void)count;
    (void)strings;
    glp_not_implemented("glCreateShaderProgramv");
    return (GLuint)0;
}

void glBindProgramPipeline(GLuint pipeline)
{
    struct {
        GLuint pipeline;
    } __attribute__((packed)) args;
    args.pipeline = pipeline;
    glp_send_cmd(OP_glBindProgramPipeline, 0, &args, sizeof(args));
}

void glDeleteProgramPipelines(GLsizei n, const GLuint * pipelines)
{
    uint32_t bytes = sizeof(GLsizei) + n * sizeof(GLuint);
    char *buf = alloca(bytes);
    *(GLsizei *)buf = n;
    if (n > 0) memcpy(buf + sizeof(GLsizei), pipelines, n * sizeof(GLuint));
    glp_send_cmd(OP_glDeleteProgramPipelines, 0, buf, bytes);
}

void glGenProgramPipelines(GLsizei n, GLuint * pipelines)
{
    struct { GLsizei n; } __attribute__((packed)) args;
    args.n = n;
    glp_call(OP_glGenProgramPipelines, &args, sizeof(args), pipelines, n * sizeof(GLuint));
}

GLboolean glIsProgramPipeline(GLuint pipeline)
{
    struct {
        GLuint pipeline;
    } __attribute__((packed)) args;
    args.pipeline = pipeline;
    GLboolean ret = 0;
    glp_call(OP_glIsProgramPipeline, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glGetProgramPipelineiv(GLuint pipeline, GLenum pname, GLint * params)
{
    (void)pipeline;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetProgramPipelineiv");
}

void glProgramUniform1i(GLuint program, GLint location, GLint v0)
{
    struct {
        GLuint program;
        GLint location;
        GLint v0;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    glp_send_cmd(OP_glProgramUniform1i, 0, &args, sizeof(args));
}

void glProgramUniform2i(GLuint program, GLint location, GLint v0, GLint v1)
{
    struct {
        GLuint program;
        GLint location;
        GLint v0;
        GLint v1;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    glp_send_cmd(OP_glProgramUniform2i, 0, &args, sizeof(args));
}

void glProgramUniform3i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2)
{
    struct {
        GLuint program;
        GLint location;
        GLint v0;
        GLint v1;
        GLint v2;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    glp_send_cmd(OP_glProgramUniform3i, 0, &args, sizeof(args));
}

void glProgramUniform4i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3)
{
    struct {
        GLuint program;
        GLint location;
        GLint v0;
        GLint v1;
        GLint v2;
        GLint v3;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    args.v3 = v3;
    glp_send_cmd(OP_glProgramUniform4i, 0, &args, sizeof(args));
}

void glProgramUniform1ui(GLuint program, GLint location, GLuint v0)
{
    struct {
        GLuint program;
        GLint location;
        GLuint v0;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    glp_send_cmd(OP_glProgramUniform1ui, 0, &args, sizeof(args));
}

void glProgramUniform2ui(GLuint program, GLint location, GLuint v0, GLuint v1)
{
    struct {
        GLuint program;
        GLint location;
        GLuint v0;
        GLuint v1;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    glp_send_cmd(OP_glProgramUniform2ui, 0, &args, sizeof(args));
}

void glProgramUniform3ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2)
{
    struct {
        GLuint program;
        GLint location;
        GLuint v0;
        GLuint v1;
        GLuint v2;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    glp_send_cmd(OP_glProgramUniform3ui, 0, &args, sizeof(args));
}

void glProgramUniform4ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3)
{
    struct {
        GLuint program;
        GLint location;
        GLuint v0;
        GLuint v1;
        GLuint v2;
        GLuint v3;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    args.v3 = v3;
    glp_send_cmd(OP_glProgramUniform4ui, 0, &args, sizeof(args));
}

void glProgramUniform1f(GLuint program, GLint location, GLfloat v0)
{
    struct {
        GLuint program;
        GLint location;
        GLfloat v0;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    glp_send_cmd(OP_glProgramUniform1f, 0, &args, sizeof(args));
}

void glProgramUniform2f(GLuint program, GLint location, GLfloat v0, GLfloat v1)
{
    struct {
        GLuint program;
        GLint location;
        GLfloat v0;
        GLfloat v1;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    glp_send_cmd(OP_glProgramUniform2f, 0, &args, sizeof(args));
}

void glProgramUniform3f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2)
{
    struct {
        GLuint program;
        GLint location;
        GLfloat v0;
        GLfloat v1;
        GLfloat v2;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    glp_send_cmd(OP_glProgramUniform3f, 0, &args, sizeof(args));
}

void glProgramUniform4f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)
{
    struct {
        GLuint program;
        GLint location;
        GLfloat v0;
        GLfloat v1;
        GLfloat v2;
        GLfloat v3;
    } __attribute__((packed)) args;
    args.program = program;
    args.location = location;
    args.v0 = v0;
    args.v1 = v1;
    args.v2 = v2;
    args.v3 = v3;
    glp_send_cmd(OP_glProgramUniform4f, 0, &args, sizeof(args));
}

void glProgramUniform1iv(GLuint program, GLint location, GLsizei count, const GLint * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform1iv");
}

void glProgramUniform2iv(GLuint program, GLint location, GLsizei count, const GLint * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform2iv");
}

void glProgramUniform3iv(GLuint program, GLint location, GLsizei count, const GLint * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform3iv");
}

void glProgramUniform4iv(GLuint program, GLint location, GLsizei count, const GLint * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform4iv");
}

void glProgramUniform1uiv(GLuint program, GLint location, GLsizei count, const GLuint * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform1uiv");
}

void glProgramUniform2uiv(GLuint program, GLint location, GLsizei count, const GLuint * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform2uiv");
}

void glProgramUniform3uiv(GLuint program, GLint location, GLsizei count, const GLuint * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform3uiv");
}

void glProgramUniform4uiv(GLuint program, GLint location, GLsizei count, const GLuint * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform4uiv");
}

void glProgramUniform1fv(GLuint program, GLint location, GLsizei count, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform1fv");
}

void glProgramUniform2fv(GLuint program, GLint location, GLsizei count, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform2fv");
}

void glProgramUniform3fv(GLuint program, GLint location, GLsizei count, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform3fv");
}

void glProgramUniform4fv(GLuint program, GLint location, GLsizei count, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)value;
    glp_not_implemented("glProgramUniform4fv");
}

void glProgramUniformMatrix2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glProgramUniformMatrix2fv");
}

void glProgramUniformMatrix3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glProgramUniformMatrix3fv");
}

void glProgramUniformMatrix4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glProgramUniformMatrix4fv");
}

void glProgramUniformMatrix2x3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glProgramUniformMatrix2x3fv");
}

void glProgramUniformMatrix3x2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glProgramUniformMatrix3x2fv");
}

void glProgramUniformMatrix2x4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glProgramUniformMatrix2x4fv");
}

void glProgramUniformMatrix4x2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glProgramUniformMatrix4x2fv");
}

void glProgramUniformMatrix3x4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glProgramUniformMatrix3x4fv");
}

void glProgramUniformMatrix4x3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
    (void)program;
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
    glp_not_implemented("glProgramUniformMatrix4x3fv");
}

void glValidateProgramPipeline(GLuint pipeline)
{
    struct {
        GLuint pipeline;
    } __attribute__((packed)) args;
    args.pipeline = pipeline;
    glp_send_cmd(OP_glValidateProgramPipeline, 0, &args, sizeof(args));
}

void glGetProgramPipelineInfoLog(GLuint pipeline, GLsizei bufSize, GLsizei * length, GLchar * infoLog)
{
    (void)pipeline;
    (void)bufSize;
    (void)length;
    (void)infoLog;
    glp_not_implemented("glGetProgramPipelineInfoLog");
}

void glBindImageTexture(GLuint unit, GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum access, GLenum format)
{
    struct {
        GLuint unit;
        GLuint texture;
        GLint level;
        GLboolean layered;
        GLint layer;
        GLenum access;
        GLenum format;
    } __attribute__((packed)) args;
    args.unit = unit;
    args.texture = texture;
    args.level = level;
    args.layered = layered;
    args.layer = layer;
    args.access = access;
    args.format = format;
    glp_send_cmd(OP_glBindImageTexture, 0, &args, sizeof(args));
}

void glGetBooleani_v(GLenum target, GLuint index, GLboolean * data)
{
    (void)target;
    (void)index;
    (void)data;
    glp_not_implemented("glGetBooleani_v");
}

void glMemoryBarrier(GLbitfield barriers)
{
    struct {
        GLbitfield barriers;
    } __attribute__((packed)) args;
    args.barriers = barriers;
    glp_send_cmd(OP_glMemoryBarrier, 0, &args, sizeof(args));
}

void glMemoryBarrierByRegion(GLbitfield barriers)
{
    struct {
        GLbitfield barriers;
    } __attribute__((packed)) args;
    args.barriers = barriers;
    glp_send_cmd(OP_glMemoryBarrierByRegion, 0, &args, sizeof(args));
}

void glTexStorage2DMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations)
{
    struct {
        GLenum target;
        GLsizei samples;
        GLenum internalformat;
        GLsizei width;
        GLsizei height;
        GLboolean fixedsamplelocations;
    } __attribute__((packed)) args;
    args.target = target;
    args.samples = samples;
    args.internalformat = internalformat;
    args.width = width;
    args.height = height;
    args.fixedsamplelocations = fixedsamplelocations;
    glp_send_cmd(OP_glTexStorage2DMultisample, 0, &args, sizeof(args));
}

void glGetMultisamplefv(GLenum pname, GLuint index, GLfloat * val)
{
    (void)pname;
    (void)index;
    (void)val;
    glp_not_implemented("glGetMultisamplefv");
}

void glSampleMaski(GLuint maskNumber, GLbitfield mask)
{
    struct {
        GLuint maskNumber;
        GLbitfield mask;
    } __attribute__((packed)) args;
    args.maskNumber = maskNumber;
    args.mask = mask;
    glp_send_cmd(OP_glSampleMaski, 0, &args, sizeof(args));
}

void glGetTexLevelParameteriv(GLenum target, GLint level, GLenum pname, GLint * params)
{
    (void)target;
    (void)level;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetTexLevelParameteriv");
}

void glGetTexLevelParameterfv(GLenum target, GLint level, GLenum pname, GLfloat * params)
{
    (void)target;
    (void)level;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetTexLevelParameterfv");
}

void glBindVertexBuffer(GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride)
{
    struct {
        GLuint bindingindex;
        GLuint buffer;
        GLintptr offset;
        GLsizei stride;
    } __attribute__((packed)) args;
    args.bindingindex = bindingindex;
    args.buffer = buffer;
    args.offset = offset;
    args.stride = stride;
    glp_send_cmd(OP_glBindVertexBuffer, 0, &args, sizeof(args));
}

void glVertexAttribFormat(GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset)
{
    struct {
        GLuint attribindex;
        GLint size;
        GLenum type;
        GLboolean normalized;
        GLuint relativeoffset;
    } __attribute__((packed)) args;
    args.attribindex = attribindex;
    args.size = size;
    args.type = type;
    args.normalized = normalized;
    args.relativeoffset = relativeoffset;
    glp_send_cmd(OP_glVertexAttribFormat, 0, &args, sizeof(args));
}

void glVertexAttribIFormat(GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset)
{
    struct {
        GLuint attribindex;
        GLint size;
        GLenum type;
        GLuint relativeoffset;
    } __attribute__((packed)) args;
    args.attribindex = attribindex;
    args.size = size;
    args.type = type;
    args.relativeoffset = relativeoffset;
    glp_send_cmd(OP_glVertexAttribIFormat, 0, &args, sizeof(args));
}

void glVertexAttribBinding(GLuint attribindex, GLuint bindingindex)
{
    struct {
        GLuint attribindex;
        GLuint bindingindex;
    } __attribute__((packed)) args;
    args.attribindex = attribindex;
    args.bindingindex = bindingindex;
    glp_send_cmd(OP_glVertexAttribBinding, 0, &args, sizeof(args));
}

void glVertexBindingDivisor(GLuint bindingindex, GLuint divisor)
{
    struct {
        GLuint bindingindex;
        GLuint divisor;
    } __attribute__((packed)) args;
    args.bindingindex = bindingindex;
    args.divisor = divisor;
    glp_send_cmd(OP_glVertexBindingDivisor, 0, &args, sizeof(args));
}

void glBlendBarrier(void)
{
    struct {
    } __attribute__((packed)) args;
    glp_send_cmd(OP_glBlendBarrier, 0, &args, sizeof(args));
}

void glCopyImageSubData(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth)
{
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
    } __attribute__((packed)) args;
    args.srcName = srcName;
    args.srcTarget = srcTarget;
    args.srcLevel = srcLevel;
    args.srcX = srcX;
    args.srcY = srcY;
    args.srcZ = srcZ;
    args.dstName = dstName;
    args.dstTarget = dstTarget;
    args.dstLevel = dstLevel;
    args.dstX = dstX;
    args.dstY = dstY;
    args.dstZ = dstZ;
    args.srcWidth = srcWidth;
    args.srcHeight = srcHeight;
    args.srcDepth = srcDepth;
    glp_send_cmd(OP_glCopyImageSubData, 0, &args, sizeof(args));
}

void glDebugMessageControl(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint * ids, GLboolean enabled)
{
    (void)source;
    (void)type;
    (void)severity;
    (void)count;
    (void)ids;
    (void)enabled;
    glp_not_implemented("glDebugMessageControl");
}

void glDebugMessageInsert(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar * buf)
{
    (void)source;
    (void)type;
    (void)id;
    (void)severity;
    (void)length;
    (void)buf;
    glp_not_implemented("glDebugMessageInsert");
}

void glDebugMessageCallback(GLDEBUGPROC callback, const void * userParam)
{
    (void)callback;
    (void)userParam;
    glp_not_implemented("glDebugMessageCallback");
}

GLuint glGetDebugMessageLog(GLuint count, GLsizei bufSize, GLenum * sources, GLenum * types, GLuint * ids, GLenum * severities, GLsizei * lengths, GLchar * messageLog)
{
    (void)count;
    (void)bufSize;
    (void)sources;
    (void)types;
    (void)ids;
    (void)severities;
    (void)lengths;
    (void)messageLog;
    glp_not_implemented("glGetDebugMessageLog");
    return (GLuint)0;
}

void glPushDebugGroup(GLenum source, GLuint id, GLsizei length, const GLchar * message)
{
    (void)source;
    (void)id;
    (void)length;
    (void)message;
    glp_not_implemented("glPushDebugGroup");
}

void glPopDebugGroup(void)
{
    struct {
    } __attribute__((packed)) args;
    glp_send_cmd(OP_glPopDebugGroup, 0, &args, sizeof(args));
}

void glObjectLabel(GLenum identifier, GLuint name, GLsizei length, const GLchar * label)
{
    (void)identifier;
    (void)name;
    (void)length;
    (void)label;
    glp_not_implemented("glObjectLabel");
}

void glGetObjectLabel(GLenum identifier, GLuint name, GLsizei bufSize, GLsizei * length, GLchar * label)
{
    (void)identifier;
    (void)name;
    (void)bufSize;
    (void)length;
    (void)label;
    glp_not_implemented("glGetObjectLabel");
}

void glObjectPtrLabel(const void * ptr, GLsizei length, const GLchar * label)
{
    (void)ptr;
    (void)length;
    (void)label;
    glp_not_implemented("glObjectPtrLabel");
}

void glGetObjectPtrLabel(const void * ptr, GLsizei bufSize, GLsizei * length, GLchar * label)
{
    (void)ptr;
    (void)bufSize;
    (void)length;
    (void)label;
    glp_not_implemented("glGetObjectPtrLabel");
}

void glGetPointerv(GLenum pname, void ** params)
{
    (void)pname;
    (void)params;
    glp_not_implemented("glGetPointerv");
}

void glEnablei(GLenum target, GLuint index)
{
    struct {
        GLenum target;
        GLuint index;
    } __attribute__((packed)) args;
    args.target = target;
    args.index = index;
    glp_send_cmd(OP_glEnablei, 0, &args, sizeof(args));
}

void glDisablei(GLenum target, GLuint index)
{
    struct {
        GLenum target;
        GLuint index;
    } __attribute__((packed)) args;
    args.target = target;
    args.index = index;
    glp_send_cmd(OP_glDisablei, 0, &args, sizeof(args));
}

void glBlendEquationi(GLuint buf, GLenum mode)
{
    struct {
        GLuint buf;
        GLenum mode;
    } __attribute__((packed)) args;
    args.buf = buf;
    args.mode = mode;
    glp_send_cmd(OP_glBlendEquationi, 0, &args, sizeof(args));
}

void glBlendEquationSeparatei(GLuint buf, GLenum modeRGB, GLenum modeAlpha)
{
    struct {
        GLuint buf;
        GLenum modeRGB;
        GLenum modeAlpha;
    } __attribute__((packed)) args;
    args.buf = buf;
    args.modeRGB = modeRGB;
    args.modeAlpha = modeAlpha;
    glp_send_cmd(OP_glBlendEquationSeparatei, 0, &args, sizeof(args));
}

void glBlendFunci(GLuint buf, GLenum src, GLenum dst)
{
    struct {
        GLuint buf;
        GLenum src;
        GLenum dst;
    } __attribute__((packed)) args;
    args.buf = buf;
    args.src = src;
    args.dst = dst;
    glp_send_cmd(OP_glBlendFunci, 0, &args, sizeof(args));
}

void glBlendFuncSeparatei(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)
{
    struct {
        GLuint buf;
        GLenum srcRGB;
        GLenum dstRGB;
        GLenum srcAlpha;
        GLenum dstAlpha;
    } __attribute__((packed)) args;
    args.buf = buf;
    args.srcRGB = srcRGB;
    args.dstRGB = dstRGB;
    args.srcAlpha = srcAlpha;
    args.dstAlpha = dstAlpha;
    glp_send_cmd(OP_glBlendFuncSeparatei, 0, &args, sizeof(args));
}

void glColorMaski(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a)
{
    struct {
        GLuint index;
        GLboolean r;
        GLboolean g;
        GLboolean b;
        GLboolean a;
    } __attribute__((packed)) args;
    args.index = index;
    args.r = r;
    args.g = g;
    args.b = b;
    args.a = a;
    glp_send_cmd(OP_glColorMaski, 0, &args, sizeof(args));
}

GLboolean glIsEnabledi(GLenum target, GLuint index)
{
    struct {
        GLenum target;
        GLuint index;
    } __attribute__((packed)) args;
    args.target = target;
    args.index = index;
    GLboolean ret = 0;
    glp_call(OP_glIsEnabledi, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glDrawElementsBaseVertex(GLenum mode, GLsizei count, GLenum type, const void * indices, GLint basevertex)
{
    (void)mode;
    (void)count;
    (void)type;
    (void)indices;
    (void)basevertex;
    glp_not_implemented("glDrawElementsBaseVertex");
}

void glDrawRangeElementsBaseVertex(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void * indices, GLint basevertex)
{
    (void)mode;
    (void)start;
    (void)end;
    (void)count;
    (void)type;
    (void)indices;
    (void)basevertex;
    glp_not_implemented("glDrawRangeElementsBaseVertex");
}

void glDrawElementsInstancedBaseVertex(GLenum mode, GLsizei count, GLenum type, const void * indices, GLsizei instancecount, GLint basevertex)
{
    (void)mode;
    (void)count;
    (void)type;
    (void)indices;
    (void)instancecount;
    (void)basevertex;
    glp_not_implemented("glDrawElementsInstancedBaseVertex");
}

void glFramebufferTexture(GLenum target, GLenum attachment, GLuint texture, GLint level)
{
    struct {
        GLenum target;
        GLenum attachment;
        GLuint texture;
        GLint level;
    } __attribute__((packed)) args;
    args.target = target;
    args.attachment = attachment;
    args.texture = texture;
    args.level = level;
    glp_send_cmd(OP_glFramebufferTexture, 0, &args, sizeof(args));
}

void glPrimitiveBoundingBox(GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW, GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW)
{
    struct {
        GLfloat minX;
        GLfloat minY;
        GLfloat minZ;
        GLfloat minW;
        GLfloat maxX;
        GLfloat maxY;
        GLfloat maxZ;
        GLfloat maxW;
    } __attribute__((packed)) args;
    args.minX = minX;
    args.minY = minY;
    args.minZ = minZ;
    args.minW = minW;
    args.maxX = maxX;
    args.maxY = maxY;
    args.maxZ = maxZ;
    args.maxW = maxW;
    glp_send_cmd(OP_glPrimitiveBoundingBox, 0, &args, sizeof(args));
}

GLenum glGetGraphicsResetStatus(void)
{
    struct {
    } __attribute__((packed)) args;
    GLenum ret = 0;
    glp_call(OP_glGetGraphicsResetStatus, &args, sizeof(args), &ret, sizeof(ret));
    return ret;
}

void glReadnPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void * data)
{
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    (void)format;
    (void)type;
    (void)bufSize;
    (void)data;
    glp_not_implemented("glReadnPixels");
}

void glGetnUniformfv(GLuint program, GLint location, GLsizei bufSize, GLfloat * params)
{
    (void)program;
    (void)location;
    (void)bufSize;
    (void)params;
    glp_not_implemented("glGetnUniformfv");
}

void glGetnUniformiv(GLuint program, GLint location, GLsizei bufSize, GLint * params)
{
    (void)program;
    (void)location;
    (void)bufSize;
    (void)params;
    glp_not_implemented("glGetnUniformiv");
}

void glGetnUniformuiv(GLuint program, GLint location, GLsizei bufSize, GLuint * params)
{
    (void)program;
    (void)location;
    (void)bufSize;
    (void)params;
    glp_not_implemented("glGetnUniformuiv");
}

void glMinSampleShading(GLfloat value)
{
    struct {
        GLfloat value;
    } __attribute__((packed)) args;
    args.value = value;
    glp_send_cmd(OP_glMinSampleShading, 0, &args, sizeof(args));
}

void glPatchParameteri(GLenum pname, GLint value)
{
    struct {
        GLenum pname;
        GLint value;
    } __attribute__((packed)) args;
    args.pname = pname;
    args.value = value;
    glp_send_cmd(OP_glPatchParameteri, 0, &args, sizeof(args));
}

void glTexParameterIiv(GLenum target, GLenum pname, const GLint * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glTexParameterIiv");
}

void glTexParameterIuiv(GLenum target, GLenum pname, const GLuint * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glTexParameterIuiv");
}

void glGetTexParameterIiv(GLenum target, GLenum pname, GLint * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetTexParameterIiv");
}

void glGetTexParameterIuiv(GLenum target, GLenum pname, GLuint * params)
{
    (void)target;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetTexParameterIuiv");
}

void glSamplerParameterIiv(GLuint sampler, GLenum pname, const GLint * param)
{
    (void)sampler;
    (void)pname;
    (void)param;
    glp_not_implemented("glSamplerParameterIiv");
}

void glSamplerParameterIuiv(GLuint sampler, GLenum pname, const GLuint * param)
{
    (void)sampler;
    (void)pname;
    (void)param;
    glp_not_implemented("glSamplerParameterIuiv");
}

void glGetSamplerParameterIiv(GLuint sampler, GLenum pname, GLint * params)
{
    (void)sampler;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetSamplerParameterIiv");
}

void glGetSamplerParameterIuiv(GLuint sampler, GLenum pname, GLuint * params)
{
    (void)sampler;
    (void)pname;
    (void)params;
    glp_not_implemented("glGetSamplerParameterIuiv");
}

void glTexBuffer(GLenum target, GLenum internalformat, GLuint buffer)
{
    struct {
        GLenum target;
        GLenum internalformat;
        GLuint buffer;
    } __attribute__((packed)) args;
    args.target = target;
    args.internalformat = internalformat;
    args.buffer = buffer;
    glp_send_cmd(OP_glTexBuffer, 0, &args, sizeof(args));
}

void glTexBufferRange(GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size)
{
    struct {
        GLenum target;
        GLenum internalformat;
        GLuint buffer;
        GLintptr offset;
        GLsizeiptr size;
    } __attribute__((packed)) args;
    args.target = target;
    args.internalformat = internalformat;
    args.buffer = buffer;
    args.offset = offset;
    args.size = size;
    glp_send_cmd(OP_glTexBufferRange, 0, &args, sizeof(args));
}

void glTexStorage3DMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations)
{
    struct {
        GLenum target;
        GLsizei samples;
        GLenum internalformat;
        GLsizei width;
        GLsizei height;
        GLsizei depth;
        GLboolean fixedsamplelocations;
    } __attribute__((packed)) args;
    args.target = target;
    args.samples = samples;
    args.internalformat = internalformat;
    args.width = width;
    args.height = height;
    args.depth = depth;
    args.fixedsamplelocations = fixedsamplelocations;
    glp_send_cmd(OP_glTexStorage3DMultisample, 0, &args, sizeof(args));
}
