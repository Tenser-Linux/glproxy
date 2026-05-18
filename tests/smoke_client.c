

#include <GLES3/gl32.h>
#include <stdio.h>

int main(void)
{
    glClearColor(0.25f, 0.5f, 0.75f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glViewport(0, 0, 1280, 720);


    GLuint sh = glCreateShader(GL_VERTEX_SHADER);
    fprintf(stderr, "smoke: glCreateShader returned %u (fake replies 0)\n", sh);


    GLuint bufs[3] = {99, 99, 99};
    glGenBuffers(3, bufs);
    fprintf(stderr, "smoke: glGenBuffers -> %u %u %u\n", bufs[0], bufs[1], bufs[2]);

    glFinish();
    return 0;
}
