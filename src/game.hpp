#pragma once
#include <array>
#include <vector>

struct Vec {
    float x, y;
    Vec operator+(Vec b) const { return {x + b.x, y + b.y}; }
    Vec operator-(Vec b) const { return {x - b.x, y - b.y}; }
    Vec operator*(float n) const { return {x * n, y * n}; }
};
struct Rect { float x, y, w, h; };
struct Tank { Vec pos; float hull, turret, cooldown; };
struct Input { int drive, turn, aim; bool fire; };
struct Shot { Vec pos, velocity; int owner; float life; };

constexpr float arenaWidth = 960;
constexpr float arenaHeight = 600;
constexpr float tankRadius = 21;
constexpr std::array<Rect, 5> walls{{
    {449, 220, 62, 160}, {235, 140, 150, 34}, {575, 426, 150, 34},
    {235, 426, 150, 34}, {575, 140, 150, 34}
}};

Vec direction(float angle);
bool touchesWall(Vec pos, float radius);

struct Game {
    std::array<Tank, 2> tanks{};
    std::array<int, 2> score{};
    std::vector<Shot> shots;
    float roundDelay = 0;
    int winner = -1;

    Game();
    void resetRound();
    void update(const std::array<Input, 2>& input, float dt);
};
