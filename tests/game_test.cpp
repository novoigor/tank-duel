#include "../src/game.hpp"
#include <cassert>

int main() {
    constexpr float step = 1.0f / 120.0f;
    const std::array<Input, 2> idle{};
    Game game;
    const Vec spawn = game.tanks[0].pos;
    game.update({{{1, 0, 0, false}, {}}}, step);
    assert(game.tanks[0].pos.x > spawn.x);
    game.update({{{0, 0, 1, false}, {}}}, step);
    assert(game.tanks[0].turret > game.tanks[0].hull);

    game.tanks[0] = {{427, 300}, 0, 0, 0};
    game.update({{{1, 0, 0, false}, {}}}, step);
    assert(game.tanks[0].pos.x == 427);
    game.tanks[0] = {{180, 95}, 0, 0, 0};
    game.tanks[1].pos = {223, 95};
    game.update({{{1, 0, 0, false}, {}}}, step);
    assert(game.tanks[0].pos.x == 180);

    game.resetRound();
    game.shots.push_back({{447, 300}, {410, 0}, 0, 1});
    game.update(idle, step);
    assert(game.shots.empty() && game.score[0] == 0);

    for (int round = 1; round <= 5; ++round) {
        game.tanks[0] = {{130, 85}, 0, 0, 0};
        game.tanks[1].pos = {235, 85};
        game.update({{{0, 0, 0, true}, {}}}, step);
        assert(game.shots.size() == 1);
        for (int i = 0; i < 50 && game.score[0] < round; ++i) game.update(idle, step);
        assert(game.score[0] == round && game.shots.empty());
        for (int i = 0; i < 110; ++i) game.update(idle, step);
        if (round < 5) assert(game.tanks[0].pos.x == spawn.x && game.roundDelay == 0);
    }
    assert(game.winner == 0 && game.score[1] == 0);
    game = Game{};
    assert(game.score[0] == 0 && game.winner == -1);
}
