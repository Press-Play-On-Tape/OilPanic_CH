#include "OilPanic.h"

static constexpr uint8_t Floor_Y = 113;
static constexpr int16_t Man_X = 41, Man_Y = 64;
static constexpr uint8_t Eyes_X = 39, Eyes_Y = 18;          // in his picture
static constexpr uint8_t Pipe_Y = 9;
static constexpr uint8_t Logo_Y = 28;
static constexpr uint8_t Drip_X = 91, Drip_Y = Pipe_Y + 7;  // over his cap
static constexpr uint8_t Menu_X = 5, Menu_Y = 68, Menu_Step = 12;

static void renderMenuLine(uint8_t line, const uint8_t *button, const char *text) {

    const int16_t y = Menu_Y + (line * Menu_Step);

    sprite4(button, Menu_X, y);
    print(text, Menu_X + 15, y + 2, Colour::Black);

}

void title_Init() {

    Sound::theme();

}

void title() {

    // The workshop.

    gfx_fillRect(0, 0, GFX_W, Floor_Y, Colour::Cream);
    gfx_hline(0, Floor_Y, GFX_W, Colour::Black);
    gfx_fillRect(0, Floor_Y + 1, GFX_W, GFX_H - Floor_Y - 1, Colour::LightGrey);
    gfx_fillRect(0, 0, GFX_W, Pipe_Y, Colour::Grey);
    sprite4(Images::Title_Pipe, 0, Pipe_Y);

    sprite4(Images::Logo_Oil, 16, Logo_Y);
    sprite4(Images::Logo_Panic, 52, Logo_Y);


    // A drop forms, falls in front of the lettering and splashes on his cap.

    const uint8_t drip = frameCount % 100;

    if (drip < 60)          sprite4(Images::Oil_Drop[drip < 30 ? 0 : 1], Drip_X, Drip_Y);
    else if (drip < 85)     sprite4(Images::Oil_Drop[2], Drip_X, Drip_Y + (drip - 60) * 2);


    // He looks round now and then.

    sprite4(Images::Title_Man, Man_X, Man_Y);

    const uint8_t look = frameCount % 120;

    if (look >= 60 && look < 72) sprite4(Images::Title_Eyes[(look - 60) / 4], Man_X + Eyes_X, Man_Y + Eyes_Y);

    if (drip >= 85) sprite4(Images::Oil_Splash[(drip - 85) / 3], Drip_X - 9, 50);


    // The menu.

    renderMenuLine(0, Images::Button_A, "Start");
    renderMenuLine(1, Images::Button_B, "Scores");
    renderMenuLine(2, cookie.data.sound ? Images::Sound_On : Images::Sound_Off, "Sound");

    if (justPressed(UP_BUTTON | DOWN_BUTTON)) {

        Sound::toggle();
        if (cookie.data.sound) Sound::play(Sound::Effect::CatchOil);

    }

    if (justPressed(A_BUTTON | START_BUTTON)) {

        seedRandom(micros());
        Sound::stopTheme();
        setGameState(GameState::Instructions);

    }
    else if (justPressed(B_BUTTON)) {

        Sound::stopTheme();
        score = 0;
        setGameState(GameState::HighScore);

    }

}
