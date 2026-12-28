#include "Player.h"

// By XPosition.

static const uint8_t XPositions[25] =    { 0, 0, 0, 5, 10, 15, 20,
                                           26, 31, 36, 41, 46,
                                           52, 57, 62, 67, 72,
                                           83, 88, 93, 98, 101,
                                           100, 100, 100 };

static const uint8_t XPositionsMap[25] = { 87, 87, 87, 87, 87, 87,
                                           88, 89, 90,
                                           91, 92, 93, 94, 95,
                                           96, 97, 98, 99, 100, 101, 102,
                                           102, 102, 102, 102 };

static const uint8_t EndPoints[25] =     { 0, 1, 0, 0, 0, 0, 0,
                                           1, 0, 0, 0, 0,
                                           1, 0, 0, 0, 0,
                                           1, 0, 0, 0, 0,
                                           0, 1, 0 };

static const uint8_t Frames[25] =        { 2, 2, 2, 0, 1, 0, 1,
                                           0, 1, 0, 1, 0,
                                           1, 0, 1, 0, 1,
                                           0, 1, 0, 1, 0,
                                           3, 3, 3 };

static inline uint8_t index(XPosition x)                { return static_cast<uint8_t>(x); }

bool Player::isEndPoint() const                         { return EndPoints[index(this->xPosition)] == 1; }
int16_t Player::getXDisplay() const                     { return XPositions[index(this->xPosition)]; }
int16_t Player::getXDisplayMap() const                  { return XPositionsMap[index(this->xPosition)]; }
uint8_t Player::getFrame() const                        { return Frames[index(this->xPosition)]; }

void Player::reset() {

    this->direction = Direction::None;
    this->xPosition = XPosition::Position_10_Oil;
    this->oilLevel = 0;

}

void Player::incXPosition() {

    if (this->isEndPoint() && this->xPosition < XPosition::Position_Outside_RH) {
        this->direction = Direction::Right;
        this->xPosition++;
    }

}

void Player::decXPosition() {

    if (this->isEndPoint() && this->xPosition > XPosition::Position_Outside_LH) {
        this->direction = Direction::Left;
        this->xPosition--;
    }

}

void Player::update() {

    if (this->direction == Direction::Left)     this->xPosition--;
    if (this->direction == Direction::Right)    this->xPosition++;

    if (this->isEndPoint()) this->direction = Direction::None;

}

bool Player::incOilLevel() {

    if (this->oilLevel >= Constants::Bucket_Max) return false;

    this->oilLevel++;
    return true;

}
