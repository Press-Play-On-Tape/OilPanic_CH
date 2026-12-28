#include <CHGame.h>

#include "Cookie.h"

Cookie cookie;

static constexpr uint32_t Magic = save::magic("OILP");
static constexpr uint8_t Version = 1;

void Cookie::load() {

    if (save::load(Magic, Version, this->data)) return;

    this->data = Data();
    this->data.sound = true;
    this->clearScores();
    this->changed = false;

}

void Cookie::flush() {

    if (!this->changed) return;
    this->changed = false;
    save::store(Magic, Version, this->data);

}

void Cookie::clearScores() {

    for (uint8_t i = 0; i < Constants::Score_Count; i++) {

        this->data.entries[i].score = 0;
        for (char &letter : this->data.entries[i].name) letter = 'A' + i;

    }

    this->save();

}

uint8_t Cookie::saveScore(uint16_t score) {

    for (uint8_t i = 0; i < Constants::Score_Count; i++) {

        if (score < this->data.entries[i].score) continue;

        for (uint8_t j = Constants::Score_Count - 1; j > i; j--) this->data.entries[j] = this->data.entries[j - 1];

        this->data.entries[i] = { score, { '?', '?', '?' } };
        this->save();
        return i;

    }

    return Constants::No_Winner;

}
