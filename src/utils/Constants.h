#pragma once

#include <stdint.h>

namespace Constants {

    constexpr uint8_t FrameRate = 50;                   // frames drawn a second

    // The game's own speed, in steps a second: it rises with the score, whatever the frame rate.

    constexpr uint8_t Speed_Start = 40;
    constexpr uint8_t Speed_Score = 8;                  // points for each step a second more
    constexpr uint8_t Speed_Max = 160;

    constexpr uint8_t Lives = 3;                        // indoors, and again outdoors
    constexpr uint8_t Bucket_Max = 3;
    constexpr uint8_t Number_Of_Oils = 6;
    constexpr uint8_t Game_Over_Delay = 32;

    constexpr uint8_t Launch_Delay_Max = 120;           // steps between drops
    constexpr uint8_t Launch_Delay_Min = 90;

    constexpr uint8_t Turn_Delay_Score_0 = 40;          // how long your colleague waits at each end:
    constexpr uint8_t Turn_Delay_Score_1 = 80;          // up to these scores ..
    constexpr uint8_t Turn_Delay_Score_2 = 120;
    constexpr uint8_t Turn_Delay_Min_0 = 20;            // .. at least this, and less than twice it
    constexpr uint8_t Turn_Delay_Min_1 = 17;
    constexpr uint8_t Turn_Delay_Min_2 = 14;
    constexpr uint8_t Turn_Delay_Min_3 = 11;

    constexpr uint8_t Name_Length = 3;
    constexpr uint8_t Score_Count = 3;
    constexpr uint8_t No_Winner = 255;

    // Where the two views are: the workshop at the top, the street below it.

    constexpr int16_t Indoors_Y = 0;
    constexpr int16_t Outdoors_Y = 64;

}
