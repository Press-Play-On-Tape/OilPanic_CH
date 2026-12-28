#pragma once

#include "../utils/Constants.h"
#include "../utils/Enums.h"

// A drop: it forms on the pipe, falls, and burns if it reaches the floor.
struct Oil {

    private:

        uint8_t x = 0;                                  // which of the three leaks
        YPosition yPosition = YPosition::None;

    public:

        uint8_t getX() const                            { return this->x; }
        YPosition getYPosition() const                  { return this->yPosition; }
        XPosition getXPosition() const;                 // where to stand to catch it

        void setX(uint8_t val)                          { this->x = val; }
        void setYPosition(YPosition val)                { this->yPosition = val; }

        void reset();
        bool update();                                  // true: it has just caught fire

        int16_t getXDisplay() const;
        int16_t getYDisplay() const;
        int16_t getXDisplayMap() const;                 // through the windows, from the street
        int16_t getYDisplayMap() const;                 // .. or -1: below them

};

struct Oils {

    private:

        Oil oils[Constants::Number_Of_Oils];
        uint8_t launchDelay = 0;

    public:

        Oil &getOil(uint8_t i)                          { return this->oils[i]; }

        void reset();
        void launchOil(uint16_t score);

};
