#pragma once

#include <stdint.h>

namespace Palettes {

    // The game's colours, in RGB444: GAME in scripts/palette.py (make_art.py
    // checks that they agree).
    static const uint16_t Game[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0xFEB,      //  2 cream
        0xC95,      //  3 tan
        0xFB8,      //  4 skin
        0xE22,      //  5 red
        0x731,      //  6 brown
        0xF81,      //  7 orange
        0xFD3,      //  8 yellow
        0x294,      //  9 green
        0x8CF,      // 10 sky
        0x25C,      // 11 blue
        0xCCD,      // 12 light grey
        0x889,      // 13 grey
        0x445,      // 14 dark grey
        0xF0F,      // 15 clear: never drawn
    };

    // The splash screen's own colours, Regicide's: SPLASH in scripts/palette.py.
    static const uint16_t Splash[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0x00F,      //  2 blue
        0x29F,      //  3 light blue
        0xF04,      //  4 red
        0xF91,      //  5 orange
        0xFF1,      //  6 yellow
        0x174,      //  7 dark green
        0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
        0xF0F,      // 15 clear: never drawn
    };

    namespace SplashColour {
        constexpr uint8_t White = 1;
    }

}

// The game's colours by name (Palettes::Game), for what the code draws itself.
namespace Colour {

    constexpr uint8_t Black = 0;
    constexpr uint8_t White = 1;
    constexpr uint8_t Cream = 2;
    constexpr uint8_t Red = 5;
    constexpr uint8_t Yellow = 8;
    constexpr uint8_t LightGrey = 12;
    constexpr uint8_t Grey = 13;

}
