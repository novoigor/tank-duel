#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <GL/gl.h>

void draw(HDC, int width, int height, float) {
    glViewport(0, 0, width, height);
    glClearColor(0.06f, 0.08f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}
