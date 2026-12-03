#include "assets/battle_data.hpp"
#include "scene/pose.hpp"

#include <cmath>
#include <cstdio>

int main() {
    int problems = 0;

    const cr::BattleAnim noWindow{};
    problems += noWindow.hasMoveWindow();

    cr::BattleAnim startsAtZero;
    startsAtZero.moveStart = 0;
    startsAtZero.moveEnd = 12;
    problems += !startsAtZero.hasMoveWindow();

    cr::BattleAnim delayedWindow;
    delayedWindow.moveStart = 7;
    delayedWindow.moveEnd = 14;
    problems += !delayedWindow.hasMoveWindow();

    cr::BattleAnim invalidWindow;
    invalidWindow.moveStart = 14;
    invalidWindow.moveEnd = 7;
    problems += invalidWindow.hasMoveWindow();

    // btlact_attack_init: the action must move (motion 1) at the other side, and the model have a window.
    problems += cr::battleApproachEnabled(0, true, startsAtZero);
    problems += cr::battleApproachEnabled(1, false, startsAtZero);
    problems += !cr::battleApproachEnabled(1, true, startsAtZero);
    problems += cr::battleApproachEnabled(1, true, noWindow);
    problems += cr::battleApproachEnabled(1, true, invalidWindow);
    problems += !cr::battleApproachEnabled(1, true, delayedWindow);

    // Motion changes are primed at the slot change, before the next 20 Hz actor update.
    // The cross-fade must begin half old / half new, reach the new first frame on its
    // second sample, and only then advance the new action's clock.
    {
        std::vector<cr::Action> actions(2);
        actions[0].duration = 30;
        actions[1].duration = 30;
        cr::MotionBlend blend;
        float oldTime = 7.0f;
        problems += blend.step(0, oldTime, 0.0f, actions); // first action: no blend source
        float newTime = 0.0f;
        problems += !blend.step(1, newTime, 0.0f, actions); // prime transition at slot change
        problems += blend.from != 0 || blend.since != 0 || blend.fromTime != 7.0f;
        problems += std::fabs(blend.weight() - 0.5f) > 1e-5f;
        problems += blend.under(actions) != &actions[0];
        problems += !blend.step(1, newTime, 1.0f, actions);
        problems += std::fabs(blend.since - 1.0f) > 1e-5f;
        problems += blend.under(actions) != nullptr; // second sample: new action alone at frame 0
        problems += std::fabs(newTime) > 1e-5f;
        const bool stillBlending = blend.step(1, newTime, 1.0f, actions);
        if (!stillBlending) newTime += 1.0f; // battle's stepBattle advances the new clock after the fade
        problems += stillBlending;
        problems += blend.from != -1 || std::fabs(newTime - 1.0f) > 1e-5f;
    }

    std::printf("battle approach + 2-frame motion blend; %d problems\n", problems);
    return problems ? 1 : 0;
}
