

#include <GLES3/gl3.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{

    glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glViewport(0, 0, 64, 64);
    glActiveTexture(GL_TEXTURE0);


    GLuint sh = glCreateShader(GL_VERTEX_SHADER);
    GLuint prog = glCreateProgram();
    GLenum err = glGetError();


    GLuint bufs[3] = { 0, 0, 0 };
    glGenBuffers(3, bufs);


    glDeleteBuffers(3, bufs);


    GLint compiled = -1;
    glGetShaderiv(sh, GL_COMPILE_STATUS, &compiled);


    GLint major = 0, minor = 0;
    glGetIntegerv(GL_MAJOR_VERSION, &major);
    glGetIntegerv(GL_MINOR_VERSION, &minor);

    glDeleteShader(sh);

    printf("arm64_smoke: shader=%u prog=%u getError=0x%x compiled=%d\n",
           sh, prog, err, compiled);
    printf("arm64_smoke: GL major.minor = %d.%d (from server)\n", major, minor);
    printf("arm64_smoke: ids returned   = %u %u %u\n", bufs[0], bufs[1], bufs[2]);
    return 0;
}
