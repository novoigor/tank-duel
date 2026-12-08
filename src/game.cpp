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
    if (winner >= 0) return;
    if (roundDelay > 0) {
        roundDelay -= dt;
        if (roundDelay <= 0) resetRound();
        return;
    }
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
        tank.cooldown -= dt;
        if (input[i].fire && tank.cooldown <= 0) {
            const Vec heading = direction(tank.turret);
            const Vec muzzle = tank.pos + heading * 22.0f;
            if (!touchesWall(muzzle, 4)) shots.push_back({muzzle, heading * 410.0f, i, 2.5f});
            tank.cooldown = 0.45f;
        }
    }

    for (Shot& shot : shots) {
        shot.pos = shot.pos + shot.velocity * dt;
        shot.life -= dt;
        if (shot.life <= 0 || touchesWall(shot.pos, 4)) {
            shot.life = 0;
            continue;
        }
        constexpr float hitRadius = tankRadius + 4;
        if (lengthSquared(shot.pos - tanks[1 - shot.owner].pos) <= hitRadius * hitRadius) {
            if (++score[shot.owner] == 5) winner = shot.owner;
            roundDelay = 0.85f;
            shots.clear();
            return;
        }
    }
    shots.erase(std::remove_if(shots.begin(), shots.end(),
                               [](const Shot& shot) { return shot.life <= 0; }), shots.end());
}
