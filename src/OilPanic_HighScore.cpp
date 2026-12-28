#include "OilPanic.h"

static constexpr uint8_t Table_Y = 27, Table_Step = 11;
static constexpr uint8_t Panel_X = 24, Panel_Width = 80;
static constexpr uint8_t Rank_X = 32, Name_X = 48, Name_Step = 6, Score_X = 77;
static constexpr uint8_t Repeat_Delay = 14, Repeat = 6;     // frames: a held button
static constexpr uint8_t Press_Delay = 50;                  // before A goes on
static constexpr uint8_t Clear_Delay = 100;                 // SELECT, held

static uint8_t winner;                                      // the place being named, or No_Winner
static uint8_t letter;
static uint8_t pressDelay;
static uint8_t held;                                        // frames, for a repeat
static uint8_t clearCounter;

void highScore_Init() {

    winner = score > 0 ? cookie.saveScore(score) : Constants::No_Winner;
    letter = 0;
    pressDelay = Press_Delay;
    held = 0;
    clearCounter = 0;

}

static void enterName() {

    char *name = cookie.data.entries[winner].name;

    // A press, then repeats while it is held ..

    held = chgame.pressed(UP_BUTTON) || chgame.pressed(DOWN_BUTTON) ? held + 1 : 0;

    bool step = justPressed(UP_BUTTON | DOWN_BUTTON);
    if (held > Repeat_Delay) {
        step = true;
        held -= Repeat;
    }

    if (step) {

        char &c = name[letter];

        if (chgame.pressed(UP_BUTTON))  c = c == '?' || c == 'Z' ? 'A' : c + 1;
        else                            c = c == '?' || c == 'A' ? 'Z' : c - 1;

    }

    if (justPressed(LEFT_BUTTON) && letter > 0) letter--;
    if (justPressed(RIGHT_BUTTON) && letter < Constants::Name_Length - 1) letter++;

    if (justPressed(A_BUTTON | START_BUTTON)) {

        // On to the first letter still to choose; or, with none, it is done ..

        for (uint8_t i = 0; i < Constants::Name_Length; i++) {
            if (name[i] == '?') {
                letter = i;
                return;
            }
        }

        cookie.save();
        winner = Constants::No_Winner;
        pressDelay = Press_Delay;

    }

}

static void renderTable() {

    gfx_fillRect(Panel_X, Table_Y - 7, Panel_Width, 42, Colour::Black);
    gfx_fillRect(Panel_X + 1, Table_Y - 6, Panel_Width - 2, 40, Colour::White);

    for (uint8_t i = 0; i < Constants::Score_Count; i++) {

        const SaveEntry &entry = cookie.data.entries[i];
        const int16_t y = Table_Y + (i * Table_Step);

        if (i == winner) gfx_fillRect(Panel_X + 2, y - 2, Panel_Width - 4, 11, Colour::Yellow);

        const char rank[2] = { static_cast<char>('1' + i), 0 };
        print(rank, Rank_X, y, Colour::Red);

        for (uint8_t j = 0; j < Constants::Name_Length; j++) {

            const char text[2] = { entry.name[j], 0 };
            const int16_t x = Name_X + (j * Name_Step);
            const bool here = i == winner && j == letter;

            if (here && (frameCount / 16) % 2 == 0) {
                gfx_fillRect(x - 1, y - 1, 6, 9, Colour::Black);
                print(text, x, y, Colour::White);
            }
            else {
                print(text, x, y, Colour::Black);
            }

        }

        char digits[5] = "0000";
        uint16_t value = entry.score;
        for (int8_t d = 3; d >= 0; d--, value /= 10) digits[d] = '0' + (value % 10);
        print(digits, Score_X, y, Colour::Black);

    }

}

void highScore() {

    if (winner != Constants::No_Winner) {

        enterName();

    }
    else {

        if (pressDelay > 0) {
            pressDelay--;
        }
        else if (justPressed(A_BUTTON | B_BUTTON | START_BUTTON)) {
            setGameState(GameState::Title);
            gfx_clear(Colour::Cream);
            return;
        }

        // SELECT, held, clears them ..

        if (chgame.pressed(SELECT_BUTTON)) {
            if (clearCounter <= Clear_Delay && ++clearCounter == Clear_Delay) {
                cookie.clearScores();
                Sound::play(Sound::Effect::FireStarted);
            }
        }
        else {
            clearCounter = 0;
        }

    }


    // Render ..

    gfx_clear(Colour::Cream);
    sprite4(Images::HighScores, 28, 3);
    renderTable();
    sprite4(Images::Title_Man, 0, 64, nullptr, 256, SPR_FLIP_H);

    if (winner != Constants::No_Winner) {
        print("Your name?", 74, 70, Colour::Black);
        print("Up, Down", 74, 80, Colour::Black);
        sprite4(Images::Button_A, 74, 90);
        print("Done", 89, 92, Colour::Black);
    }
    else if (clearCounter > 0 && clearCounter < Clear_Delay) {
        print("Clearing", 78, 76, Colour::Red);
        gfx_fillRect(78, 86, clearCounter * 40 / Clear_Delay, 3, Colour::Red);
    }
    else if (pressDelay == 0) {
        print("Press", 80, 80, Colour::Black);
        sprite4(Images::Button_A, 107, 78);
    }

}
