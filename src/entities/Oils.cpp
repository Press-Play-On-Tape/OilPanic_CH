#include "Oils.h"
#include "../sounds/Sound.h"
#include "../utils/Random.h"

static const uint8_t XDisplay[3] =          { 29, 56, 87 };
static const uint8_t XDisplayMap[3] =       { 51, 59, 76 };
static const XPosition XPositions[3] =      { XPosition::Position_5_Oil, XPosition::Position_10_Oil, XPosition::Position_15_Oil };

// By YPosition, up to Falling_13.

static const uint8_t YDisplay[14] =         { 7, 7, 7, 7, 11, 15, 19, 23, 27, 31, 35, 39, 43, 47 };
static const uint8_t YDisplayWindow[14] =   { 18, 18, 18, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28 };
static const uint8_t YDisplayDoor[14] =     { 18, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30 };

XPosition Oil::getXPosition() const         { return XPositions[this->x]; }
int16_t Oil::getXDisplay() const            { return XDisplay[this->x]; }
int16_t Oil::getXDisplayMap() const         { return XDisplayMap[this->x]; }

int16_t Oil::getYDisplay() const {

    return this->yPosition <= YPosition::Falling_13 ? YDisplay[static_cast<uint8_t>(this->yPosition)] : 0;

}

int16_t Oil::getYDisplayMap() const {

    const uint8_t y = static_cast<uint8_t>(this->yPosition);

    if (this->x == 2)                               return this->yPosition <= YPosition::Falling_13 ? YDisplayDoor[y] : -1;
    if (this->yPosition < YPosition::Falling_12)    return YDisplayWindow[y];
    return -1;

}

void Oil::reset() {

    this->x = 0;
    this->yPosition = YPosition::None;

}

bool Oil::update() {

    if (this->yPosition == YPosition::None) return false;

    this->yPosition++;
    if (this->yPosition < YPosition::Fire_00) Sound::play(Sound::Effect::Drip);

    return this->yPosition == YPosition::Fire_00;

}

void Oils::reset() {

    this->launchDelay = Constants::Launch_Delay_Max / 2;
    for (Oil &oil : this->oils) oil.reset();

}

void Oils::launchOil(uint16_t score) {

    if (--this->launchDelay > 0) return;

    for (Oil &oil : this->oils) {

        if (oil.getYPosition() != YPosition::None) continue;

        oil.setYPosition(YPosition::StartDrip_00);
        oil.setX(randomRange(0, 3));
        break;

    }

    this->launchDelay = score < 240 ? Constants::Launch_Delay_Max - (score / 10) : Constants::Launch_Delay_Min;

}
