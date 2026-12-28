#pragma once

#include "../utils/Constants.h"
#include "../utils/Enums.h"

// Your colleague, on the balcony: he runs from end to end, and waits a while at each.
struct Catcher {

    static constexpr uint8_t Last = 24;                 // x at the right-hand end

    private:

        Direction direction = Direction::Left;
        uint8_t x = 8;
        uint8_t turnDelay = 0;

    public:

        void setX(uint8_t val)                          { this->x = val; }
        void setDirection(Direction val)                { this->direction = val; }

        void reset();
        void update(uint16_t score);
        bool isCatching(Direction side) const;

        int16_t getXDisplay() const;
        int16_t getXDisplayMap() const;                 // on the board on the wall
        uint8_t getFrame() const;

};
