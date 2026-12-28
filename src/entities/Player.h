#pragma once

#include "../utils/Constants.h"
#include "../utils/Enums.h"

// You, along the workshop: he runs between the three places drops fall and the two doors.
struct Player {

    private:

        Direction direction = Direction::None;
        XPosition xPosition = XPosition::Position_10_Oil;
        uint8_t oilLevel = 0;

        bool isEndPoint() const;                        // somewhere he stops

    public:

        XPosition getXPosition() const                  { return this->xPosition; }
        uint8_t getOilLevel() const                     { return this->oilLevel; }

        void setXPosition(XPosition val)                { this->xPosition = val; }
        void setOilLevel(uint8_t val)                   { this->oilLevel = val; }

        void reset();
        void update();
        void incXPosition();
        void decXPosition();
        bool incOilLevel();                             // false: the bucket is full

        int16_t getXDisplay() const;
        int16_t getXDisplayMap() const;                 // on the board on the wall
        uint8_t getFrame() const;

};
