#pragma once

#include <stdint.h>
#include "Constants.h"

// What is remembered: the high scores and the sound setting. On CHGame it is a
// save:: record in flash. save() only marks it changed: flush() writes it, clear of
// the screen's DMA (OilPanic_CH.ino).
struct SaveEntry {
    uint16_t score;
    char name[Constants::Name_Length];                  // '?': not entered yet
};

struct Cookie {

    struct Data {
        SaveEntry entries[Constants::Score_Count];      // the best first
        bool sound;
    };

    Data data;

    void load();
    void save()                         { this->changed = true; }
    void flush();

    void clearScores();
    uint8_t saveScore(uint16_t score);                  // its place, or No_Winner

    private:

        bool changed = false;

};

extern Cookie cookie;
