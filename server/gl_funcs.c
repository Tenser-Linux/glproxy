
#include "gl_funcs.h"
#include <dlfcn.h>
#include <stdio.h>

struct gl_funcs g_gl;

int glp_load_gl_funcs(void *m)
{
    int missing = 0;
    void *p;
    p = dlsym(m, "glActiveTexture");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glActiveTexture\n"); missing++; }
    g_gl.glActiveTexture = p;
    p = dlsym(m, "glAttachShader");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glAttachShader\n"); missing++; }
    g_gl.glAttachShader = p;
    p = dlsym(m, "glBindAttribLocation");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindAttribLocation\n"); missing++; }
    g_gl.glBindAttribLocation = p;
    p = dlsym(m, "glBindBuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindBuffer\n"); missing++; }
    g_gl.glBindBuffer = p;
    p = dlsym(m, "glBindFramebuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindFramebuffer\n"); missing++; }
    g_gl.glBindFramebuffer = p;
    p = dlsym(m, "glBindRenderbuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindRenderbuffer\n"); missing++; }
    g_gl.glBindRenderbuffer = p;
    p = dlsym(m, "glBindTexture");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindTexture\n"); missing++; }
    g_gl.glBindTexture = p;
    p = dlsym(m, "glBlendColor");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBlendColor\n"); missing++; }
    g_gl.glBlendColor = p;
    p = dlsym(m, "glBlendEquation");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBlendEquation\n"); missing++; }
    g_gl.glBlendEquation = p;
    p = dlsym(m, "glBlendEquationSeparate");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBlendEquationSeparate\n"); missing++; }
    g_gl.glBlendEquationSeparate = p;
    p = dlsym(m, "glBlendFunc");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBlendFunc\n"); missing++; }
    g_gl.glBlendFunc = p;
    p = dlsym(m, "glBlendFuncSeparate");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBlendFuncSeparate\n"); missing++; }
    g_gl.glBlendFuncSeparate = p;
    p = dlsym(m, "glBufferData");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBufferData\n"); missing++; }
    g_gl.glBufferData = p;
    p = dlsym(m, "glBufferSubData");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBufferSubData\n"); missing++; }
    g_gl.glBufferSubData = p;
    p = dlsym(m, "glCheckFramebufferStatus");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glCheckFramebufferStatus\n"); missing++; }
    g_gl.glCheckFramebufferStatus = p;
    p = dlsym(m, "glClear");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glClear\n"); missing++; }
    g_gl.glClear = p;
    p = dlsym(m, "glClearColor");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glClearColor\n"); missing++; }
    g_gl.glClearColor = p;
    p = dlsym(m, "glClearDepthf");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glClearDepthf\n"); missing++; }
    g_gl.glClearDepthf = p;
    p = dlsym(m, "glClearStencil");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glClearStencil\n"); missing++; }
    g_gl.glClearStencil = p;
    p = dlsym(m, "glColorMask");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glColorMask\n"); missing++; }
    g_gl.glColorMask = p;
    p = dlsym(m, "glCompileShader");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glCompileShader\n"); missing++; }
    g_gl.glCompileShader = p;
    p = dlsym(m, "glCopyTexImage2D");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glCopyTexImage2D\n"); missing++; }
    g_gl.glCopyTexImage2D = p;
    p = dlsym(m, "glCopyTexSubImage2D");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glCopyTexSubImage2D\n"); missing++; }
    g_gl.glCopyTexSubImage2D = p;
    p = dlsym(m, "glCreateProgram");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glCreateProgram\n"); missing++; }
    g_gl.glCreateProgram = p;
    p = dlsym(m, "glCreateShader");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glCreateShader\n"); missing++; }
    g_gl.glCreateShader = p;
    p = dlsym(m, "glCullFace");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glCullFace\n"); missing++; }
    g_gl.glCullFace = p;
    p = dlsym(m, "glDeleteBuffers");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteBuffers\n"); missing++; }
    g_gl.glDeleteBuffers = p;
    p = dlsym(m, "glDeleteFramebuffers");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteFramebuffers\n"); missing++; }
    g_gl.glDeleteFramebuffers = p;
    p = dlsym(m, "glDeleteProgram");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteProgram\n"); missing++; }
    g_gl.glDeleteProgram = p;
    p = dlsym(m, "glDeleteRenderbuffers");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteRenderbuffers\n"); missing++; }
    g_gl.glDeleteRenderbuffers = p;
    p = dlsym(m, "glDeleteShader");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteShader\n"); missing++; }
    g_gl.glDeleteShader = p;
    p = dlsym(m, "glDeleteTextures");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteTextures\n"); missing++; }
    g_gl.glDeleteTextures = p;
    p = dlsym(m, "glDepthFunc");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDepthFunc\n"); missing++; }
    g_gl.glDepthFunc = p;
    p = dlsym(m, "glDepthMask");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDepthMask\n"); missing++; }
    g_gl.glDepthMask = p;
    p = dlsym(m, "glDepthRangef");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDepthRangef\n"); missing++; }
    g_gl.glDepthRangef = p;
    p = dlsym(m, "glDetachShader");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDetachShader\n"); missing++; }
    g_gl.glDetachShader = p;
    p = dlsym(m, "glDisable");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDisable\n"); missing++; }
    g_gl.glDisable = p;
    p = dlsym(m, "glDisableVertexAttribArray");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDisableVertexAttribArray\n"); missing++; }
    g_gl.glDisableVertexAttribArray = p;
    p = dlsym(m, "glDrawArrays");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDrawArrays\n"); missing++; }
    g_gl.glDrawArrays = p;
    p = dlsym(m, "glDrawElements");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDrawElements\n"); missing++; }
    g_gl.glDrawElements = p;
    p = dlsym(m, "glEnable");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glEnable\n"); missing++; }
    g_gl.glEnable = p;
    p = dlsym(m, "glEnableVertexAttribArray");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glEnableVertexAttribArray\n"); missing++; }
    g_gl.glEnableVertexAttribArray = p;
    p = dlsym(m, "glFinish");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glFinish\n"); missing++; }
    g_gl.glFinish = p;
    p = dlsym(m, "glFlush");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glFlush\n"); missing++; }
    g_gl.glFlush = p;
    p = dlsym(m, "glFramebufferRenderbuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glFramebufferRenderbuffer\n"); missing++; }
    g_gl.glFramebufferRenderbuffer = p;
    p = dlsym(m, "glFramebufferTexture2D");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glFramebufferTexture2D\n"); missing++; }
    g_gl.glFramebufferTexture2D = p;
    p = dlsym(m, "glFrontFace");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glFrontFace\n"); missing++; }
    g_gl.glFrontFace = p;
    p = dlsym(m, "glGenBuffers");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGenBuffers\n"); missing++; }
    g_gl.glGenBuffers = p;
    p = dlsym(m, "glGenerateMipmap");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGenerateMipmap\n"); missing++; }
    g_gl.glGenerateMipmap = p;
    p = dlsym(m, "glGenFramebuffers");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGenFramebuffers\n"); missing++; }
    g_gl.glGenFramebuffers = p;
    p = dlsym(m, "glGenRenderbuffers");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGenRenderbuffers\n"); missing++; }
    g_gl.glGenRenderbuffers = p;
    p = dlsym(m, "glGenTextures");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGenTextures\n"); missing++; }
    g_gl.glGenTextures = p;
    p = dlsym(m, "glGetAttribLocation");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetAttribLocation\n"); missing++; }
    g_gl.glGetAttribLocation = p;
    p = dlsym(m, "glGetBooleanv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetBooleanv\n"); missing++; }
    g_gl.glGetBooleanv = p;
    p = dlsym(m, "glGetError");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetError\n"); missing++; }
    g_gl.glGetError = p;
    p = dlsym(m, "glGetFloatv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetFloatv\n"); missing++; }
    g_gl.glGetFloatv = p;
    p = dlsym(m, "glGetFramebufferAttachmentParameteriv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetFramebufferAttachmentParameteriv\n"); missing++; }
    g_gl.glGetFramebufferAttachmentParameteriv = p;
    p = dlsym(m, "glGetIntegerv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetIntegerv\n"); missing++; }
    g_gl.glGetIntegerv = p;
    p = dlsym(m, "glGetProgramiv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetProgramiv\n"); missing++; }
    g_gl.glGetProgramiv = p;
    p = dlsym(m, "glGetProgramInfoLog");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetProgramInfoLog\n"); missing++; }
    g_gl.glGetProgramInfoLog = p;
    p = dlsym(m, "glGetRenderbufferParameteriv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetRenderbufferParameteriv\n"); missing++; }
    g_gl.glGetRenderbufferParameteriv = p;
    p = dlsym(m, "glGetShaderiv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetShaderiv\n"); missing++; }
    g_gl.glGetShaderiv = p;
    p = dlsym(m, "glGetShaderInfoLog");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetShaderInfoLog\n"); missing++; }
    g_gl.glGetShaderInfoLog = p;
    p = dlsym(m, "glGetString");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetString\n"); missing++; }
    g_gl.glGetString = p;
    p = dlsym(m, "glGetUniformLocation");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetUniformLocation\n"); missing++; }
    g_gl.glGetUniformLocation = p;
    p = dlsym(m, "glHint");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glHint\n"); missing++; }
    g_gl.glHint = p;
    p = dlsym(m, "glIsBuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsBuffer\n"); missing++; }
    g_gl.glIsBuffer = p;
    p = dlsym(m, "glIsEnabled");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsEnabled\n"); missing++; }
    g_gl.glIsEnabled = p;
    p = dlsym(m, "glIsFramebuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsFramebuffer\n"); missing++; }
    g_gl.glIsFramebuffer = p;
    p = dlsym(m, "glIsProgram");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsProgram\n"); missing++; }
    g_gl.glIsProgram = p;
    p = dlsym(m, "glIsRenderbuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsRenderbuffer\n"); missing++; }
    g_gl.glIsRenderbuffer = p;
    p = dlsym(m, "glIsShader");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsShader\n"); missing++; }
    g_gl.glIsShader = p;
    p = dlsym(m, "glIsTexture");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsTexture\n"); missing++; }
    g_gl.glIsTexture = p;
    p = dlsym(m, "glLineWidth");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glLineWidth\n"); missing++; }
    g_gl.glLineWidth = p;
    p = dlsym(m, "glLinkProgram");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glLinkProgram\n"); missing++; }
    g_gl.glLinkProgram = p;
    p = dlsym(m, "glPixelStorei");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glPixelStorei\n"); missing++; }
    g_gl.glPixelStorei = p;
    p = dlsym(m, "glPolygonOffset");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glPolygonOffset\n"); missing++; }
    g_gl.glPolygonOffset = p;
    p = dlsym(m, "glReadPixels");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glReadPixels\n"); missing++; }
    g_gl.glReadPixels = p;
    p = dlsym(m, "glReleaseShaderCompiler");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glReleaseShaderCompiler\n"); missing++; }
    g_gl.glReleaseShaderCompiler = p;
    p = dlsym(m, "glRenderbufferStorage");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glRenderbufferStorage\n"); missing++; }
    g_gl.glRenderbufferStorage = p;
    p = dlsym(m, "glSampleCoverage");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glSampleCoverage\n"); missing++; }
    g_gl.glSampleCoverage = p;
    p = dlsym(m, "glScissor");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glScissor\n"); missing++; }
    g_gl.glScissor = p;
    p = dlsym(m, "glShaderSource");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glShaderSource\n"); missing++; }
    g_gl.glShaderSource = p;
    p = dlsym(m, "glStencilFunc");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glStencilFunc\n"); missing++; }
    g_gl.glStencilFunc = p;
    p = dlsym(m, "glStencilFuncSeparate");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glStencilFuncSeparate\n"); missing++; }
    g_gl.glStencilFuncSeparate = p;
    p = dlsym(m, "glStencilMask");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glStencilMask\n"); missing++; }
    g_gl.glStencilMask = p;
    p = dlsym(m, "glStencilMaskSeparate");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glStencilMaskSeparate\n"); missing++; }
    g_gl.glStencilMaskSeparate = p;
    p = dlsym(m, "glStencilOp");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glStencilOp\n"); missing++; }
    g_gl.glStencilOp = p;
    p = dlsym(m, "glStencilOpSeparate");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glStencilOpSeparate\n"); missing++; }
    g_gl.glStencilOpSeparate = p;
    p = dlsym(m, "glTexImage2D");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glTexImage2D\n"); missing++; }
    g_gl.glTexImage2D = p;
    p = dlsym(m, "glTexParameterf");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glTexParameterf\n"); missing++; }
    g_gl.glTexParameterf = p;
    p = dlsym(m, "glTexParameteri");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glTexParameteri\n"); missing++; }
    g_gl.glTexParameteri = p;
    p = dlsym(m, "glTexSubImage2D");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glTexSubImage2D\n"); missing++; }
    g_gl.glTexSubImage2D = p;
    p = dlsym(m, "glUniform1f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform1f\n"); missing++; }
    g_gl.glUniform1f = p;
    p = dlsym(m, "glUniform1fv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform1fv\n"); missing++; }
    g_gl.glUniform1fv = p;
    p = dlsym(m, "glUniform1i");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform1i\n"); missing++; }
    g_gl.glUniform1i = p;
    p = dlsym(m, "glUniform1iv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform1iv\n"); missing++; }
    g_gl.glUniform1iv = p;
    p = dlsym(m, "glUniform2f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform2f\n"); missing++; }
    g_gl.glUniform2f = p;
    p = dlsym(m, "glUniform2fv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform2fv\n"); missing++; }
    g_gl.glUniform2fv = p;
    p = dlsym(m, "glUniform2i");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform2i\n"); missing++; }
    g_gl.glUniform2i = p;
    p = dlsym(m, "glUniform2iv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform2iv\n"); missing++; }
    g_gl.glUniform2iv = p;
    p = dlsym(m, "glUniform3f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform3f\n"); missing++; }
    g_gl.glUniform3f = p;
    p = dlsym(m, "glUniform3fv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform3fv\n"); missing++; }
    g_gl.glUniform3fv = p;
    p = dlsym(m, "glUniform3i");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform3i\n"); missing++; }
    g_gl.glUniform3i = p;
    p = dlsym(m, "glUniform3iv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform3iv\n"); missing++; }
    g_gl.glUniform3iv = p;
    p = dlsym(m, "glUniform4f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform4f\n"); missing++; }
    g_gl.glUniform4f = p;
    p = dlsym(m, "glUniform4fv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform4fv\n"); missing++; }
    g_gl.glUniform4fv = p;
    p = dlsym(m, "glUniform4i");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform4i\n"); missing++; }
    g_gl.glUniform4i = p;
    p = dlsym(m, "glUniform4iv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform4iv\n"); missing++; }
    g_gl.glUniform4iv = p;
    p = dlsym(m, "glUniformMatrix2fv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniformMatrix2fv\n"); missing++; }
    g_gl.glUniformMatrix2fv = p;
    p = dlsym(m, "glUniformMatrix3fv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniformMatrix3fv\n"); missing++; }
    g_gl.glUniformMatrix3fv = p;
    p = dlsym(m, "glUniformMatrix4fv");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniformMatrix4fv\n"); missing++; }
    g_gl.glUniformMatrix4fv = p;
    p = dlsym(m, "glUseProgram");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUseProgram\n"); missing++; }
    g_gl.glUseProgram = p;
    p = dlsym(m, "glValidateProgram");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glValidateProgram\n"); missing++; }
    g_gl.glValidateProgram = p;
    p = dlsym(m, "glVertexAttrib1f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexAttrib1f\n"); missing++; }
    g_gl.glVertexAttrib1f = p;
    p = dlsym(m, "glVertexAttrib2f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexAttrib2f\n"); missing++; }
    g_gl.glVertexAttrib2f = p;
    p = dlsym(m, "glVertexAttrib3f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexAttrib3f\n"); missing++; }
    g_gl.glVertexAttrib3f = p;
    p = dlsym(m, "glVertexAttrib4f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexAttrib4f\n"); missing++; }
    g_gl.glVertexAttrib4f = p;
    p = dlsym(m, "glVertexAttribPointer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexAttribPointer\n"); missing++; }
    g_gl.glVertexAttribPointer = p;
    p = dlsym(m, "glViewport");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glViewport\n"); missing++; }
    g_gl.glViewport = p;
    p = dlsym(m, "glReadBuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glReadBuffer\n"); missing++; }
    g_gl.glReadBuffer = p;
    p = dlsym(m, "glCopyTexSubImage3D");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glCopyTexSubImage3D\n"); missing++; }
    g_gl.glCopyTexSubImage3D = p;
    p = dlsym(m, "glGenQueries");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGenQueries\n"); missing++; }
    g_gl.glGenQueries = p;
    p = dlsym(m, "glDeleteQueries");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteQueries\n"); missing++; }
    g_gl.glDeleteQueries = p;
    p = dlsym(m, "glIsQuery");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsQuery\n"); missing++; }
    g_gl.glIsQuery = p;
    p = dlsym(m, "glBeginQuery");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBeginQuery\n"); missing++; }
    g_gl.glBeginQuery = p;
    p = dlsym(m, "glEndQuery");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glEndQuery\n"); missing++; }
    g_gl.glEndQuery = p;
    p = dlsym(m, "glUnmapBuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUnmapBuffer\n"); missing++; }
    g_gl.glUnmapBuffer = p;
    p = dlsym(m, "glDrawBuffers");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDrawBuffers\n"); missing++; }
    g_gl.glDrawBuffers = p;
    p = dlsym(m, "glBlitFramebuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBlitFramebuffer\n"); missing++; }
    g_gl.glBlitFramebuffer = p;
    p = dlsym(m, "glRenderbufferStorageMultisample");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glRenderbufferStorageMultisample\n"); missing++; }
    g_gl.glRenderbufferStorageMultisample = p;
    p = dlsym(m, "glFramebufferTextureLayer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glFramebufferTextureLayer\n"); missing++; }
    g_gl.glFramebufferTextureLayer = p;
    p = dlsym(m, "glMapBufferRange");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glMapBufferRange\n"); missing++; }
    g_gl.glMapBufferRange = p;
    p = dlsym(m, "glFlushMappedBufferRange");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glFlushMappedBufferRange\n"); missing++; }
    g_gl.glFlushMappedBufferRange = p;
    p = dlsym(m, "glBindVertexArray");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindVertexArray\n"); missing++; }
    g_gl.glBindVertexArray = p;
    p = dlsym(m, "glDeleteVertexArrays");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteVertexArrays\n"); missing++; }
    g_gl.glDeleteVertexArrays = p;
    p = dlsym(m, "glGenVertexArrays");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGenVertexArrays\n"); missing++; }
    g_gl.glGenVertexArrays = p;
    p = dlsym(m, "glIsVertexArray");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsVertexArray\n"); missing++; }
    g_gl.glIsVertexArray = p;
    p = dlsym(m, "glBeginTransformFeedback");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBeginTransformFeedback\n"); missing++; }
    g_gl.glBeginTransformFeedback = p;
    p = dlsym(m, "glEndTransformFeedback");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glEndTransformFeedback\n"); missing++; }
    g_gl.glEndTransformFeedback = p;
    p = dlsym(m, "glBindBufferRange");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindBufferRange\n"); missing++; }
    g_gl.glBindBufferRange = p;
    p = dlsym(m, "glBindBufferBase");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindBufferBase\n"); missing++; }
    g_gl.glBindBufferBase = p;
    p = dlsym(m, "glVertexAttribI4i");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexAttribI4i\n"); missing++; }
    g_gl.glVertexAttribI4i = p;
    p = dlsym(m, "glVertexAttribI4ui");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexAttribI4ui\n"); missing++; }
    g_gl.glVertexAttribI4ui = p;
    p = dlsym(m, "glUniform1ui");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform1ui\n"); missing++; }
    g_gl.glUniform1ui = p;
    p = dlsym(m, "glUniform2ui");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform2ui\n"); missing++; }
    g_gl.glUniform2ui = p;
    p = dlsym(m, "glUniform3ui");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform3ui\n"); missing++; }
    g_gl.glUniform3ui = p;
    p = dlsym(m, "glUniform4ui");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniform4ui\n"); missing++; }
    g_gl.glUniform4ui = p;
    p = dlsym(m, "glClearBufferfi");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glClearBufferfi\n"); missing++; }
    g_gl.glClearBufferfi = p;
    p = dlsym(m, "glGetStringi");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetStringi\n"); missing++; }
    g_gl.glGetStringi = p;
    p = dlsym(m, "glCopyBufferSubData");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glCopyBufferSubData\n"); missing++; }
    g_gl.glCopyBufferSubData = p;
    p = dlsym(m, "glUniformBlockBinding");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUniformBlockBinding\n"); missing++; }
    g_gl.glUniformBlockBinding = p;
    p = dlsym(m, "glDrawArraysInstanced");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDrawArraysInstanced\n"); missing++; }
    g_gl.glDrawArraysInstanced = p;
    p = dlsym(m, "glFenceSync");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glFenceSync\n"); missing++; }
    g_gl.glFenceSync = p;
    p = dlsym(m, "glIsSync");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsSync\n"); missing++; }
    g_gl.glIsSync = p;
    p = dlsym(m, "glDeleteSync");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteSync\n"); missing++; }
    g_gl.glDeleteSync = p;
    p = dlsym(m, "glClientWaitSync");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glClientWaitSync\n"); missing++; }
    g_gl.glClientWaitSync = p;
    p = dlsym(m, "glWaitSync");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glWaitSync\n"); missing++; }
    g_gl.glWaitSync = p;
    p = dlsym(m, "glGenSamplers");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGenSamplers\n"); missing++; }
    g_gl.glGenSamplers = p;
    p = dlsym(m, "glDeleteSamplers");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteSamplers\n"); missing++; }
    g_gl.glDeleteSamplers = p;
    p = dlsym(m, "glIsSampler");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsSampler\n"); missing++; }
    g_gl.glIsSampler = p;
    p = dlsym(m, "glBindSampler");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindSampler\n"); missing++; }
    g_gl.glBindSampler = p;
    p = dlsym(m, "glSamplerParameteri");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glSamplerParameteri\n"); missing++; }
    g_gl.glSamplerParameteri = p;
    p = dlsym(m, "glSamplerParameterf");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glSamplerParameterf\n"); missing++; }
    g_gl.glSamplerParameterf = p;
    p = dlsym(m, "glVertexAttribDivisor");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexAttribDivisor\n"); missing++; }
    g_gl.glVertexAttribDivisor = p;
    p = dlsym(m, "glBindTransformFeedback");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindTransformFeedback\n"); missing++; }
    g_gl.glBindTransformFeedback = p;
    p = dlsym(m, "glDeleteTransformFeedbacks");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteTransformFeedbacks\n"); missing++; }
    g_gl.glDeleteTransformFeedbacks = p;
    p = dlsym(m, "glGenTransformFeedbacks");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGenTransformFeedbacks\n"); missing++; }
    g_gl.glGenTransformFeedbacks = p;
    p = dlsym(m, "glIsTransformFeedback");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsTransformFeedback\n"); missing++; }
    g_gl.glIsTransformFeedback = p;
    p = dlsym(m, "glPauseTransformFeedback");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glPauseTransformFeedback\n"); missing++; }
    g_gl.glPauseTransformFeedback = p;
    p = dlsym(m, "glResumeTransformFeedback");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glResumeTransformFeedback\n"); missing++; }
    g_gl.glResumeTransformFeedback = p;
    p = dlsym(m, "glProgramParameteri");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramParameteri\n"); missing++; }
    g_gl.glProgramParameteri = p;
    p = dlsym(m, "glTexStorage2D");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glTexStorage2D\n"); missing++; }
    g_gl.glTexStorage2D = p;
    p = dlsym(m, "glTexStorage3D");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glTexStorage3D\n"); missing++; }
    g_gl.glTexStorage3D = p;
    p = dlsym(m, "glDispatchCompute");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDispatchCompute\n"); missing++; }
    g_gl.glDispatchCompute = p;
    p = dlsym(m, "glDispatchComputeIndirect");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDispatchComputeIndirect\n"); missing++; }
    g_gl.glDispatchComputeIndirect = p;
    p = dlsym(m, "glFramebufferParameteri");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glFramebufferParameteri\n"); missing++; }
    g_gl.glFramebufferParameteri = p;
    p = dlsym(m, "glUseProgramStages");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glUseProgramStages\n"); missing++; }
    g_gl.glUseProgramStages = p;
    p = dlsym(m, "glActiveShaderProgram");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glActiveShaderProgram\n"); missing++; }
    g_gl.glActiveShaderProgram = p;
    p = dlsym(m, "glBindProgramPipeline");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindProgramPipeline\n"); missing++; }
    g_gl.glBindProgramPipeline = p;
    p = dlsym(m, "glDeleteProgramPipelines");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDeleteProgramPipelines\n"); missing++; }
    g_gl.glDeleteProgramPipelines = p;
    p = dlsym(m, "glGenProgramPipelines");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGenProgramPipelines\n"); missing++; }
    g_gl.glGenProgramPipelines = p;
    p = dlsym(m, "glIsProgramPipeline");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsProgramPipeline\n"); missing++; }
    g_gl.glIsProgramPipeline = p;
    p = dlsym(m, "glProgramUniform1i");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform1i\n"); missing++; }
    g_gl.glProgramUniform1i = p;
    p = dlsym(m, "glProgramUniform2i");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform2i\n"); missing++; }
    g_gl.glProgramUniform2i = p;
    p = dlsym(m, "glProgramUniform3i");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform3i\n"); missing++; }
    g_gl.glProgramUniform3i = p;
    p = dlsym(m, "glProgramUniform4i");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform4i\n"); missing++; }
    g_gl.glProgramUniform4i = p;
    p = dlsym(m, "glProgramUniform1ui");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform1ui\n"); missing++; }
    g_gl.glProgramUniform1ui = p;
    p = dlsym(m, "glProgramUniform2ui");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform2ui\n"); missing++; }
    g_gl.glProgramUniform2ui = p;
    p = dlsym(m, "glProgramUniform3ui");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform3ui\n"); missing++; }
    g_gl.glProgramUniform3ui = p;
    p = dlsym(m, "glProgramUniform4ui");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform4ui\n"); missing++; }
    g_gl.glProgramUniform4ui = p;
    p = dlsym(m, "glProgramUniform1f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform1f\n"); missing++; }
    g_gl.glProgramUniform1f = p;
    p = dlsym(m, "glProgramUniform2f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform2f\n"); missing++; }
    g_gl.glProgramUniform2f = p;
    p = dlsym(m, "glProgramUniform3f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform3f\n"); missing++; }
    g_gl.glProgramUniform3f = p;
    p = dlsym(m, "glProgramUniform4f");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glProgramUniform4f\n"); missing++; }
    g_gl.glProgramUniform4f = p;
    p = dlsym(m, "glValidateProgramPipeline");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glValidateProgramPipeline\n"); missing++; }
    g_gl.glValidateProgramPipeline = p;
    p = dlsym(m, "glBindImageTexture");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindImageTexture\n"); missing++; }
    g_gl.glBindImageTexture = p;
    p = dlsym(m, "glMemoryBarrier");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glMemoryBarrier\n"); missing++; }
    g_gl.glMemoryBarrier = p;
    p = dlsym(m, "glMemoryBarrierByRegion");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glMemoryBarrierByRegion\n"); missing++; }
    g_gl.glMemoryBarrierByRegion = p;
    p = dlsym(m, "glTexStorage2DMultisample");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glTexStorage2DMultisample\n"); missing++; }
    g_gl.glTexStorage2DMultisample = p;
    p = dlsym(m, "glSampleMaski");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glSampleMaski\n"); missing++; }
    g_gl.glSampleMaski = p;
    p = dlsym(m, "glBindVertexBuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBindVertexBuffer\n"); missing++; }
    g_gl.glBindVertexBuffer = p;
    p = dlsym(m, "glVertexAttribFormat");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexAttribFormat\n"); missing++; }
    g_gl.glVertexAttribFormat = p;
    p = dlsym(m, "glVertexAttribIFormat");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexAttribIFormat\n"); missing++; }
    g_gl.glVertexAttribIFormat = p;
    p = dlsym(m, "glVertexAttribBinding");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexAttribBinding\n"); missing++; }
    g_gl.glVertexAttribBinding = p;
    p = dlsym(m, "glVertexBindingDivisor");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glVertexBindingDivisor\n"); missing++; }
    g_gl.glVertexBindingDivisor = p;
    p = dlsym(m, "glBlendBarrier");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBlendBarrier\n"); missing++; }
    g_gl.glBlendBarrier = p;
    p = dlsym(m, "glCopyImageSubData");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glCopyImageSubData\n"); missing++; }
    g_gl.glCopyImageSubData = p;
    p = dlsym(m, "glPopDebugGroup");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glPopDebugGroup\n"); missing++; }
    g_gl.glPopDebugGroup = p;
    p = dlsym(m, "glEnablei");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glEnablei\n"); missing++; }
    g_gl.glEnablei = p;
    p = dlsym(m, "glDisablei");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glDisablei\n"); missing++; }
    g_gl.glDisablei = p;
    p = dlsym(m, "glBlendEquationi");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBlendEquationi\n"); missing++; }
    g_gl.glBlendEquationi = p;
    p = dlsym(m, "glBlendEquationSeparatei");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBlendEquationSeparatei\n"); missing++; }
    g_gl.glBlendEquationSeparatei = p;
    p = dlsym(m, "glBlendFunci");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBlendFunci\n"); missing++; }
    g_gl.glBlendFunci = p;
    p = dlsym(m, "glBlendFuncSeparatei");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glBlendFuncSeparatei\n"); missing++; }
    g_gl.glBlendFuncSeparatei = p;
    p = dlsym(m, "glColorMaski");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glColorMaski\n"); missing++; }
    g_gl.glColorMaski = p;
    p = dlsym(m, "glIsEnabledi");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glIsEnabledi\n"); missing++; }
    g_gl.glIsEnabledi = p;
    p = dlsym(m, "glFramebufferTexture");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glFramebufferTexture\n"); missing++; }
    g_gl.glFramebufferTexture = p;
    p = dlsym(m, "glPrimitiveBoundingBox");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glPrimitiveBoundingBox\n"); missing++; }
    g_gl.glPrimitiveBoundingBox = p;
    p = dlsym(m, "glGetGraphicsResetStatus");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glGetGraphicsResetStatus\n"); missing++; }
    g_gl.glGetGraphicsResetStatus = p;
    p = dlsym(m, "glMinSampleShading");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glMinSampleShading\n"); missing++; }
    g_gl.glMinSampleShading = p;
    p = dlsym(m, "glPatchParameteri");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glPatchParameteri\n"); missing++; }
    g_gl.glPatchParameteri = p;
    p = dlsym(m, "glTexBuffer");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glTexBuffer\n"); missing++; }
    g_gl.glTexBuffer = p;
    p = dlsym(m, "glTexBufferRange");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glTexBufferRange\n"); missing++; }
    g_gl.glTexBufferRange = p;
    p = dlsym(m, "glTexStorage3DMultisample");
    if (!p) { fprintf(stderr, "glproxy-srv: missing glTexStorage3DMultisample\n"); missing++; }
    g_gl.glTexStorage3DMultisample = p;
    return missing;
}
