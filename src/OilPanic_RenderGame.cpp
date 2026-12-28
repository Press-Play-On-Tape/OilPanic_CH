#include "OilPanic.h"

static inline uint8_t steps(ThrowOil from)      { return static_cast<uint8_t>(throwOil) - static_cast<uint8_t>(from); }

// 0 to 3 as a fire grows, and back again.
static uint8_t fireFrame(const Oil &oil) {

    const uint8_t age = static_cast<uint8_t>(oil.getYPosition()) - static_cast<uint8_t>(YPosition::Fire_00);
    return age < 4 ? age : 7 - age;

}


// ----------------------------------------------------------------------------
//  The street ..
//
void renderOutdoors(int16_t y) {

    sprite4(Images::Outdoors, 0, y);

}

void renderPlayer_Outdoors(int16_t y) {

    switch (player.getXPosition()) {

        case XPosition::Position_Outside_LH:    sprite4(Images::Player_Outside[0], 15, y + 14); break;
        case XPosition::Position_Throwing_LH:   sprite4(Images::Player_Outside[1], 15, y + 14); break;
        case XPosition::Position_Outside_RH:    sprite4(Images::Player_Outside[2], 88, y + 14); break;
        case XPosition::Position_Throwing_RH:   sprite4(Images::Player_Outside[3], 88, y + 14); break;
        default: break;

    }

}

void renderThrowingOil(int16_t y) {

    switch (throwOil) {

        case ThrowOil::LH_Top:      sprite4(Images::Throw_LH[0], 13, y + 31); break;
        case ThrowOil::LH_Middle:   sprite4(Images::Throw_LH[1], 12, y + 35); break;
        case ThrowOil::LH_Bottom:   sprite4(Images::Throw_LH[2], 13, y + 39); break;

        case ThrowOil::LH_Miss_Down_Start ... ThrowOil::LH_Miss_Down_End:
            {
                const uint8_t step = steps(ThrowOil::LH_Miss_Down_Start);
                sprite4(Images::Throw_LH[1], 12 - (step / 4), y + 39 + (step * 4));
            }
            break;

        case ThrowOil::LH_Miss_Bottom_Start ... ThrowOil::LH_Miss_Bottom_End_Of_Splash:
            sprite4(Images::Oil_Splash[steps(ThrowOil::LH_Miss_Bottom_Start)], -1, y + 70);
            break;

        case ThrowOil::RH_Top:      sprite4(Images::Throw_RH[0], 112, y + 31); break;
        case ThrowOil::RH_Middle:   sprite4(Images::Throw_RH[1], 113, y + 35); break;
        case ThrowOil::RH_Bottom:   sprite4(Images::Throw_RH[2], 112, y + 39); break;

        case ThrowOil::RH_Miss_Down_Start ... ThrowOil::RH_Miss_Down_End:
            {
                const uint8_t step = steps(ThrowOil::RH_Miss_Down_Start);
                sprite4(Images::Throw_RH[1], 113 + (step / 4), y + 39 + (step * 4));
            }
            break;

        case ThrowOil::RH_Miss_Bottom_Start ... ThrowOil::RH_Miss_Bottom_End_Of_Splash:
            sprite4(Images::Oil_Splash[steps(ThrowOil::RH_Miss_Bottom_Start)], 105, y + 70);
            break;

        default: break;

    }

}

void renderCatcher(int16_t y) {

    sprite4(Images::Catcher[catcher.getFrame()], catcher.getXDisplay(), y + 41);

}

void renderBystanders(int16_t y) {

    const bool him = throwOil >= ThrowOil::LH_Miss_Bottom_Start && throwOil <= ThrowOil::LH_Miss_Bottom_End;
    const bool her = throwOil >= ThrowOil::RH_Miss_Bottom_Start && throwOil <= ThrowOil::RH_Miss_Bottom_End;

    sprite4(Images::Bystanders[him ? 1 : 0], 2, y + 76);
    sprite4(Images::Bystanders[her ? 3 : 2], 108, y + 76);

}

// The drops, as seen through the top floor's windows.
void renderOil_Outdoors(const Oil &oil, int16_t y) {

    switch (oil.getYPosition()) {

        case YPosition::StartDrip_00 ... YPosition::Falling_13:

            if (oil.getYDisplayMap() >= 0) gfx_pixel(oil.getXDisplayMap(), y + oil.getYDisplayMap(), Colour::Black);
            break;

        case YPosition::Fire_00 ... YPosition::Fire_07:

            if (oil.getX() == 2) sprite4(Images::Oil_Fire_Map[fireFrame(oil)], oil.getXDisplayMap() - 1, y + 28);
            break;

        default: break;

    }

}

void renderMisses_Outdoors(uint8_t misses, int16_t y) {

    for (uint8_t i = 0; i < misses; i++) sprite4(Images::Outside_Miss, 121 - (i * 7), y + 1);

}


// ----------------------------------------------------------------------------
//  The workshop ..
//
void renderIndoors(int16_t y) {

    sprite4(Images::Indoors, 0, y);

}

void renderPlayer_Indoors(int16_t y) {

    const int16_t x = player.getXDisplay();
    const uint8_t oil = player.getOilLevel();

    sprite4(Images::Player[player.getFrame()], x, y + 29);

    if (oil == 0) return;

    switch (player.getXPosition()) {

        case XPosition::Position_Tipping_LH:    sprite4(Images::Bucket_Tilt_LH[oil - 1], 0, y + 38); break;
        case XPosition::Position_Tipping_RH:    sprite4(Images::Bucket_Tilt_RH[oil - 1], 126, y + 37); break;
        default:                                sprite4(Images::Bucket_Oil[oil - 1], x + 1, y + 33); break;

    }

}

void renderMap(int16_t y) {

    gfx_vline(player.getXDisplayMap() - 4, y + 21, 3, Colour::Red);
    gfx_vline(catcher.getXDisplayMap() - 4, y + 27, 3, Colour::Black);

}

void renderOil_Indoors(const Oil &oil, int16_t y) {

    const int16_t x = oil.getXDisplay();

    switch (oil.getYPosition()) {

        case YPosition::StartDrip_00 ... YPosition::StartDrip_01:   sprite4(Images::Oil_Drop[0], x, y + oil.getYDisplay()); break;
        case YPosition::StartDrip_02 ... YPosition::StartDrip_03:   sprite4(Images::Oil_Drop[1], x, y + oil.getYDisplay()); break;
        case YPosition::Falling_04 ... YPosition::Falling_13:       sprite4(Images::Oil_Drop[2], x, y + oil.getYDisplay()); break;
        case YPosition::Fire_00 ... YPosition::Fire_07:             sprite4(Images::Oil_Fire[fireFrame(oil)], x - 1, y + 24); break;
        default: break;

    }

}

void renderMisses_Indoors(uint8_t misses, int16_t y) {

    for (uint8_t i = 0; i < misses; i++) sprite4(Images::Life, 120 - (i * 8), y + 16);
    if (misses > 0) sprite4(Images::Miss, 108, y + 24);

}

void renderScore(int16_t y) {

    uint16_t value = score;
    int16_t x = 119;

    for (uint8_t i = 0; i < 3 || value > 0; i++, x -= 4) {

        sprite4(Images::Score_Digits[value % 10], x, y + 10);
        value /= 10;

    }

}
