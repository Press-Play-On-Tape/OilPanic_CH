#include "Sound.h"
#include "Sounds.h"
#include "../utils/Cookie.h"

namespace Sound {

    static_assert(Sounds::EFFECT_COUNT == static_cast<uint8_t>(Effect::COUNT), "one for each Effect");

    void begin() {

        audio::begin(Sounds::EFFECTS, Sounds::EFFECT_COUNT, true);
        audio::setOn(cookie.data.sound);

    }

    void toggle() {

        cookie.data.sound = !cookie.data.sound;
        cookie.save();
        audio::setOn(cookie.data.sound);

    }

    void play(Effect effect)    { audio::sfx(effect); }
    void theme()                { audio::melody(Sounds::THEME, false); }
    void stopTheme()            { audio::stopMusic(); }

}
