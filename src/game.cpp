#include "game.hpp"
#include <algorithm>
#include <cmath>

Vec direction(float angle) { return {std::cos(angle), std::sin(angle)}; }

static float lengthSquared(Vec v) { return v.x * v.x + v.y * v.y; }

bool touchesWall(Vec pos, float radius) {
    if (pos.x < radius || pos.x > arenaWidth - radius ||
        pos.y < radius || pos.y > arenaHeight - radius) return true;
    for (const Rect& wall : walls) {
        const Vec nearest{std::clamp(pos.x, wall.x, wall.x + wall.w),
                          std::clamp(pos.y, wall.y, wall.y + wall.h)};
        if (lengthSquared(pos - nearest) <= radius * radius) return true;
    }
    return false;
}

Game::Game() { resetRound(); }

void Game::resetRound() {
    tanks = {{{{110, 300}, 0, 0, 0}, {{850, 300}, 3.141593f, 3.141593f, 0}}};
    shots.clear();
    roundDelay = 0;
}

void Game::update(const std::array<Input, 2>& input, float dt) {
    for (int i = 0; i < 2; ++i) {
        Tank& tank = tanks[i];
        const float turn = input[i].turn * 2.9f * dt;
        tank.hull += turn;
        tank.turret += turn + input[i].aim * 3.5f * dt;
        const Vec target = tank.pos + direction(tank.hull) * (input[i].drive * 154.0f * dt);
        if (!touchesWall(target, tankRadius) &&
            lengthSquared(target - tanks[1 - i].pos) >= 4 * tankRadius * tankRadius) {
            tank.pos = target;
        }
    }
}
