#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <GL/gl.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include "game.hpp"

namespace {
constexpr float canvasHeight = 700;
constexpr float step = 1.0f / 120.0f;

bool down(int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; }
int axis(int positive, int negative) { return int(down(positive)) - int(down(negative)); }

void color(unsigned rgb) {
    glColor3ub((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255);
}

void box(float x, float y, float w, float h, unsigned rgb) {
    color(rgb);
    glRectf(x, y, x + w, y + h);
}

void disk(Vec center, float radius, unsigned rgb) {
    color(rgb);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(center.x, center.y);
    for (int i = 0; i <= 24; ++i) {
        const Vec point = center + direction(i * 6.283185f / 24) * radius;
        glVertex2f(point.x, point.y);
    }
    glEnd();
}

void text(HDC dc, float x, float y, const char* value, unsigned rgb) {
    static const GLuint font = [dc] {
        const GLuint base = glGenLists(96);
        HGDIOBJ oldFont = SelectObject(dc, GetStockObject(ANSI_FIXED_FONT));
        wglUseFontBitmapsA(dc, 32, 96, base);
        SelectObject(dc, oldFont);
        return base;
    }();
    color(rgb);
    glRasterPos2f(x, y);
    glListBase(font - 32);
    glCallLists(static_cast<GLsizei>(std::strlen(value)), GL_UNSIGNED_BYTE, value);
}

void drawTank(const Tank& tank, unsigned paint, bool hit) {
    disk(tank.pos + Vec{3, 5}, 24, 0x101923);
    glPushMatrix();
    glTranslatef(tank.pos.x, tank.pos.y, 0);
    glRotatef(tank.hull * 57.29578f, 0, 0, 1);
    for (float track : {-16.0f, 10.0f}) {
        box(-17, track, 34, 6, 0x101620);
        for (int i = -14; i < 16; i += 5) box(float(i), track + 1, 2, 4, 0x48515b);
    }
    box(-16, -10, 32, 20, paint);
    box(12, -9, 3, 18, 0xe9f1fb);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(tank.pos.x, tank.pos.y, 0);
    glRotatef(tank.turret * 57.29578f, 0, 0, 1);
    box(2, -3, 23, 6, hit ? 0xfff1d0 : 0xe9f1fb);
    box(20, -4, 5, 8, 0x647486);
    disk({0, 0}, 9, 0x152334);
    disk({0, 0}, 6, hit ? 0xfff1d0 : paint);
    glPopMatrix();
}
}

void draw(HDC dc, int width, int height, float dt) {
    static Game game;
    static float lag = 0;
    static bool resetHeld = false;
    const bool reset = dt > 0 && down('R');
    if (reset && !resetHeld) game = Game{};
    resetHeld = reset;
    const std::array<Input, 2> input{{
        {axis('W', 'S'), axis('D', 'A'), axis('E', 'Q'), down('F')},
        {axis(VK_UP, VK_DOWN), axis(VK_RIGHT, VK_LEFT), axis('O', 'U'), down('P')}
    }};
    lag += std::min(dt, 0.1f);
    while (lag >= step) {
        game.update(input, step);
        lag -= step;
    }

    glClearColor(0.035f, 0.053f, 0.079f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    const float scale = std::min(width / arenaWidth, height / canvasHeight);
    const int viewWidth = int(arenaWidth * scale);
    const int viewHeight = int(canvasHeight * scale);
    glViewport((width - viewWidth) / 2, (height - viewHeight) / 2, viewWidth, viewHeight);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, arenaWidth, canvasHeight, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    constexpr unsigned blue = 0x53c7f1;
    constexpr unsigned orange = 0xffaa60;
    text(dc, 19, 24, "TANK DUEL", 0xf3f7fa);
    char scoreLine[64];
    std::snprintf(scoreLine, sizeof(scoreLine), "BLUE  %d  /  %d  AMBER", game.score[0], game.score[1]);
    text(dc, 390, 24, scoreLine, 0xf3f7fa);
    text(dc, 786, 24, "FIRST TO 5", 0xa2b4c6);

    glPushMatrix();
    glTranslatef(0, 39, 0);
    box(0, 0, arenaWidth, arenaHeight, 0x172534);
    for (int x = 0; x < arenaWidth; x += 40) box(float(x), 0, 1, arenaHeight, 0x203143);
    for (int y = 0; y < arenaHeight; y += 40) box(0, float(y), arenaWidth, 1, 0x203143);
    for (const Rect& wall : walls) {
        box(wall.x + 4, wall.y + 6, wall.w, wall.h, 0x0f1926);
        box(wall.x, wall.y, wall.w, wall.h, 0x526479);
        box(wall.x + 3, wall.y + 3, wall.w - 6, 4, 0x8293a5);
    }
    drawTank(game.tanks[0], blue, game.roundDelay > 0);
    drawTank(game.tanks[1], orange, game.roundDelay > 0);
    for (const Shot& shot : game.shots) {
        disk(shot.pos, 6, shot.owner == 0 ? blue : orange);
        disk(shot.pos, 3, 0xfff1d0);
    }
    if (game.winner >= 0) {
        box(322, 267, 316, 66, 0x0e1722);
        text(dc, 352, 294, game.winner == 0 ? "BLUE WINS" : "AMBER WINS", 0xf3f7fa);
        text(dc, 352, 316, "Press R for a new match", 0xa2b4c6);
    }
    glPopMatrix();
    text(dc, 19, 665, "BLUE   WASD / Q E / F", blue);
    text(dc, 340, 665, "AMBER  ARROWS / U O / P", orange);
    text(dc, 700, 665, "R  RESET   ESC  EXIT", 0xa2b4c6);
    text(dc, 19, 685, "Drive and turn / Aim turret / Fire", 0xa2b4c6);
}
