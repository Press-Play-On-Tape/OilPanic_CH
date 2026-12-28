#include "Catcher.h"
#include "../utils/Random.h"

// By direction (is he going right?), then x.

static const uint8_t XPositions[2][25] = {
    {  6, 14, 14, 22, 22, 30, 30, 38, 38, 46, 46, 54, 54, 62, 62, 70, 70, 72, 72, 78, 78, 78, 86, 86, 90 },
    {  6,  9,  9,  9, 13, 13, 21, 21, 29, 29, 35, 35, 43, 43, 51, 51, 59, 59, 67, 67, 75, 75, 83, 83, 90 },
};

static const uint8_t Frames[2][25] = {
    {  0,  1,  1,  0,  0,  1,  1,  0,  0,  1,  1,  0,  0,  1,  1,  0,  0,  2,  3,  4,  5,  5,  6,  6,  5 },
    {  0,  1,  1,  2,  3,  4,  6,  6,  5,  5,  6,  6,  5,  5,  6,  6,  5,  5,  6,  6,  5,  5,  6,  6,  5 },
};

static const uint8_t XPositionsMap[25] = {
    87, 88, 89, 90, 90, 91, 91, 92, 92, 93, 93, 94, 94, 95, 96, 97, 97, 98, 98, 99, 99, 100, 100, 101, 102,
};

int16_t Catcher::getXDisplay() const                    { return XPositions[this->direction == Direction::Right][this->x]; }
int16_t Catcher::getXDisplayMap() const                 { return XPositionsMap[this->x]; }
uint8_t Catcher::getFrame() const                       { return Frames[this->direction == Direction::Right][this->x]; }

void Catcher::reset() {

    this->direction = Direction::Left;
    this->x = 8;
    this->turnDelay = 0;

}

bool Catcher::isCatching(Direction side) const {

    return this->x == (side == Direction::Left ? 0 : Last);

}

void Catcher::update(uint16_t score) {

    switch (this->direction) {

        case Direction::Left:   if (this->x > 0) this->x--; break;
        case Direction::Right:  if (this->x < Last) this->x++; break;

        default:

            if (this->turnDelay > 0) this->turnDelay--;

            if (this->turnDelay == 0) {
                this->direction = this->x == 0 ? Direction::Right : Direction::Left;
                this->x += this->x == 0 ? 1 : -1;
            }

            return;

    }

    if (this->x == 0 || this->x == Last) {              // he waits, for less time as the score goes up

        const uint8_t least = score <= Constants::Turn_Delay_Score_0 ? Constants::Turn_Delay_Min_0
                            : score <= Constants::Turn_Delay_Score_1 ? Constants::Turn_Delay_Min_1
                            : score <= Constants::Turn_Delay_Score_2 ? Constants::Turn_Delay_Min_2
                                                                     : Constants::Turn_Delay_Min_3;
        this->direction = Direction::None;
        this->turnDelay = randomRange(least, least * 2);

    }

}
