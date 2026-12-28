#pragma once

// The Arduboy's sounds, note for note, for CHGame's one buzzer.

#include <CHGame.h>

namespace Sounds {

    AUDIO_STEPS(DRIP)         = { AUDIO_STEP(220, 0, 20) };
    AUDIO_STEPS(CATCH_OIL)    = { AUDIO_STEP(175, 0, 20), AUDIO_STEP(392, 0, 20) };
    AUDIO_STEPS(FIRE_STARTED) = { AUDIO_STEP(44, 0, 50), AUDIO_STEP(33, 0, 50), AUDIO_STEP(55, 0, 50) };
    AUDIO_STEPS(SCORE_ADDED)  = { AUDIO_STEP(220, 0, 180), AUDIO_STEP(147, 0, 180), AUDIO_STEP(330, 0, 180) };
    AUDIO_STEPS(OIL_FALLING)  = {
        AUDIO_STEP(784, 0, 50), AUDIO_STEP(659, 0, 50), AUDIO_STEP(523, 0, 50), AUDIO_STEP(880, 0, 50),
        AUDIO_STEP(349, 0, 50), AUDIO_STEP(294, 0, 50), AUDIO_STEP(494, 0, 50),
        AUDIO_STEP(196, 0, 50), AUDIO_STEP(165, 0, 50), AUDIO_STEP(131, 0, 50), AUDIO_STEP(220, 0, 50),
        AUDIO_STEP(87, 0, 50), AUDIO_STEP(73, 0, 50), AUDIO_STEP(123, 0, 50),
        AUDIO_STEP(123, 0, 50), AUDIO_REST(20), AUDIO_STEP(123, 0, 50), AUDIO_REST(20), AUDIO_STEP(123, 0, 50) };

    // In the order of Sound::Effect.
    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(DRIP, 0),
        AUDIO_EFFECT(CATCH_OIL, 1),
        AUDIO_EFFECT(FIRE_STARTED, 2),
        AUDIO_EFFECT(SCORE_ADDED, 2),
        AUDIO_EFFECT(OIL_FALLING, 2),
    };

    constexpr uint8_t EFFECT_COUNT = sizeof(EFFECTS) / sizeof(EFFECTS[0]);

    // The title's tune (original/Sounds/Panic.mid): (MIDI note, quavers) pairs.
    static const uint8_t THEME_NOTES[] = {
        67, 2, 74, 1, 67, 2, 74, 3, 79, 1, 66, 1, 67, 1, 71, 1,
        76, 2, 66, 1, 67, 2, 71, 3, 79, 1, 79, 1, 67, 1, 71, 1,
        67, 2, 74, 1, 67, 2, 74, 3, 79, 1, 66, 1, 67, 1, 71, 1,
        76, 2, 66, 1, 67, 2, 71, 3, 79, 1, 79, 1, 67, 1, 71, 1,
        72, 1, 76, 1, 79, 1, 74, 2, 79, 1, 71, 1, 74, 1, 79, 1,
        74, 3, 74, 9,
    };

    static const audio::Melody THEME = { THEME_NOTES, sizeof(THEME_NOTES) / 2, 208, 8 };

}
