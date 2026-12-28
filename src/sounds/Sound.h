#pragma once

#include <stdint.h>

// The game's sounds (the tables are in Sounds.h, compiled in Sound.cpp alone).
namespace Sound {

    enum class Effect : uint8_t {
        Drip, CatchOil, FireStarted, ScoreAdded, Falling, COUNT
    };

    void begin();
    void toggle();                      // on or off, and remembers it
    void play(Effect effect);
    void theme();                       // from the start, once
    void stopTheme();

}
