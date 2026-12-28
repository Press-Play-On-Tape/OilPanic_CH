#include "OilPanic.h"

Player player;
Catcher catcher;
Oils oils;
ThrowOil throwOil = ThrowOil::None;
uint8_t outdoorsYOffset = 0;
uint16_t score = 0;
uint8_t livesIndoors = Constants::Lives;
uint8_t livesOutdoors = Constants::Lives;
bool gameOver = false;

static uint8_t gameOverCounter = 0;
static uint8_t thrownOil = 0;                               // how much is on its way down
static bool thrownWell = false;                             // your colleague was there when you threw it
static bool paused = false;
static uint8_t presses = 0;                                 // buttons pressed since the last step
static uint8_t stepTime = 0;                                // .. towards the next one
static uint16_t stepCount = 0;

static inline bool isStep(uint8_t every)                    { return stepCount % every == 0; }


// ----------------------------------------------------------------------------
//  Initialise game ..
//
void playGame_Init() {

    oils.reset();
    player.reset();
    catcher.reset();

    throwOil = ThrowOil::None;
    outdoorsYOffset = 0;
    score = 0;
    livesIndoors = Constants::Lives;
    livesOutdoors = Constants::Lives;
    gameOver = false;
    gameOverCounter = 0;
    paused = false;
    presses = 0;
    stepTime = 0;
    stepCount = 0;

}

static void loseLife(uint8_t &lives) {

    if (gameOver) return;                                   // (something can still be falling)

    lives--;
    audio::led(audio::LED_TRIPLE);

    if (lives == 0) {
        gameOver = true;
        gameOverCounter = Constants::Game_Over_Delay;
    }

}


// ----------------------------------------------------------------------------
//  The oil you threw ..
//
static void throwBucket(Direction side) {

    const bool left = side == Direction::Left;

    player.setXPosition(left ? XPosition::Position_Throwing_LH : XPosition::Position_Throwing_RH);
    if (player.getOilLevel() == 0) return;

    thrownOil = player.getOilLevel();
    thrownWell = catcher.isCatching(side);
    throwOil = left ? ThrowOil::LH_Top : ThrowOil::RH_Top;
    player.setOilLevel(0);

}

static void updateThrowOil() {

    switch (throwOil) {

        case ThrowOil::LH_Top:
        case ThrowOil::RH_Top:
        case ThrowOil::LH_Miss_Bottom_Start ... ThrowOil::LH_Miss_Bottom_End:
        case ThrowOil::RH_Miss_Bottom_Start ... ThrowOil::RH_Miss_Bottom_End:
            throwOil++;
            break;

        case ThrowOil::LH_Middle:
        case ThrowOil::RH_Middle:
            {
                const bool left = throwOil == ThrowOil::LH_Middle;

                if (thrownWell || catcher.isCatching(left ? Direction::Left : Direction::Right)) {

                    throwOil = left ? ThrowOil::LH_Bottom : ThrowOil::RH_Bottom;
                    score += thrownOil;
                    audio::led(audio::LED_BLINK);
                    Sound::play(Sound::Effect::ScoreAdded);

                }
                else {

                    throwOil = left ? ThrowOil::LH_Miss_Down_Start : ThrowOil::RH_Miss_Down_Start;
                    Sound::play(Sound::Effect::Falling);

                }
            }
            break;

        case ThrowOil::LH_Miss_Down_Start ... ThrowOil::LH_Miss_Down_End:
        case ThrowOil::RH_Miss_Down_Start ... ThrowOil::RH_Miss_Down_End:

            throwOil++;
            outdoorsYOffset += 4;
            if (throwOil == ThrowOil::LH_Miss_Bottom_Start || throwOil == ThrowOil::RH_Miss_Bottom_Start) loseLife(livesOutdoors);
            break;

        case ThrowOil::LH_Miss_Up_Start ... ThrowOil::LH_Miss_Up_NearlyEnd:
        case ThrowOil::RH_Miss_Up_Start ... ThrowOil::RH_Miss_Up_NearlyEnd:

            if (gameOver) break;                            // the last one stays in view
            throwOil++;
            outdoorsYOffset -= 4;
            break;

        case ThrowOil::LH_Bottom:
        case ThrowOil::RH_Bottom:
        case ThrowOil::LH_Miss_Up_End:
        case ThrowOil::RH_Miss_Up_End:
            throwOil = ThrowOil::None;
            break;

        default: break;

    }

}


// ----------------------------------------------------------------------------
//  The drops ..
//
static void updateOils() {

    // They fall at half the speed while you are at a door ..

    const XPosition x = player.getXPosition();
    const uint8_t fallSteps = x <= XPosition::Position_Tipping_LH || x >= XPosition::Position_Tipping_RH ? 16 : 8;

    for (uint8_t i = 0; i < Constants::Number_Of_Oils; i++) {

        Oil &oil = oils.getOil(i);

        if (oil.getYPosition() == YPosition::None) continue;

        if (oil.getYPosition() >= YPosition::Fire_00) {
            if (isStep(2)) oil.update();
        }
        else if (isStep(fallSteps) && oil.update() && !gameOver) {
            Sound::play(Sound::Effect::FireStarted);
            loseLife(livesIndoors);
        }

    }

    if (!gameOver) oils.launchOil(score);

}

static void catchOil() {

    for (uint8_t i = 0; i < Constants::Number_Of_Oils; i++) {

        Oil &oil = oils.getOil(i);

        if (oil.getXPosition() != player.getXPosition()) continue;
        if (oil.getYPosition() < YPosition::Falling_09 || oil.getYPosition() > YPosition::Falling_11) continue;

        if (player.incOilLevel()) {
            oil.setYPosition(YPosition::None);
            score++;
            Sound::play(Sound::Effect::CatchOil);
        }

    }

}


// ----------------------------------------------------------------------------
//  Moving. At a door, going on through it throws the bucket's oil ..
//
static void movePlayer(uint8_t pressed) {

    const bool left = pressed & LEFT_BUTTON;
    const bool right = pressed & (RIGHT_BUTTON | B_BUTTON);

    if (!isOutside(player.getXPosition())) {

        if (isStep(2)) player.update();
        if (!isOutside(player.getXPosition())) {
            if (left) player.decXPosition();
            if (right) player.incXPosition();
        }
        return;

    }

    // Not while the last lot is still falling, unless there is nothing to throw ..

    const bool canThrow = throwOil == ThrowOil::None || player.getOilLevel() == 0;

    switch (player.getXPosition()) {

        case XPosition::Position_Outside_LH:
            if (left && canThrow)   throwBucket(Direction::Left);
            else if (right)         player.incXPosition();
            break;

        case XPosition::Position_Throwing_LH:
            if (right)              player.setXPosition(XPosition::Position_Outside_LH);
            break;

        case XPosition::Position_Outside_RH:
            if (right && canThrow)  throwBucket(Direction::Right);
            else if (left)          player.decXPosition();
            break;

        case XPosition::Position_Throwing_RH:
            if (left)               player.setXPosition(XPosition::Position_Outside_RH);
            break;

        default: break;

    }

}


// ----------------------------------------------------------------------------
//  A step of the game ..
//
static void updateGame(uint8_t pressed) {

    stepCount++;

    if (gameOverCounter > 0) gameOverCounter--;
    if (!gameOver && isStep(4)) catcher.update(score);
    if (isStep(2)) updateThrowOil();

    updateOils();

    if (!gameOver) {
        movePlayer(pressed);
        catchOil();
    }

}

// A yellow box in the middle of the screen, for words ..
static void renderPanel(int16_t width, int16_t height) {

    const int16_t x = (GFX_W - width) / 2;
    const int16_t y = (GFX_H - height) / 2;

    gfx_fillRect(x, y, width, height, Colour::Black);
    gfx_fillRect(x + 1, y + 1, width - 2, height - 2, Colour::Yellow);

}

static void renderGame() {

    const int16_t outdoorsY = Constants::Outdoors_Y - outdoorsYOffset;
    const int16_t indoorsY = Constants::Indoors_Y;

    renderOutdoors(outdoorsY);
    for (uint8_t i = 0; i < Constants::Number_Of_Oils; i++) renderOil_Outdoors(oils.getOil(i), outdoorsY);
    renderPlayer_Outdoors(outdoorsY);
    renderThrowingOil(outdoorsY);
    renderCatcher(outdoorsY);
    renderBystanders(outdoorsY);

    renderIndoors(indoorsY);
    renderMap(indoorsY);
    if (!isOutside(player.getXPosition())) renderPlayer_Indoors(indoorsY);
    for (uint8_t i = 0; i < Constants::Number_Of_Oils; i++) renderOil_Indoors(oils.getOil(i), indoorsY);
    renderScore(indoorsY);
    renderMisses_Indoors(Constants::Lives - livesIndoors, indoorsY);

    renderMisses_Outdoors(Constants::Lives - livesOutdoors, Constants::Outdoors_Y);

    if (gameOver && gameOverCounter == 0) {
        // Just above the street, clear of both counts of misses ..
        sprite4(Images::GameOver, (GFX_W - Images::GameOver_Width) / 2, Constants::Outdoors_Y - Images::GameOver_Height);
    }

}


// ----------------------------------------------------------------------------
//  Update game and render ..
//
void playGame() {

    if (gameOver) {

        if (gameOverCounter == 0 && justPressed(A_BUTTON | START_BUTTON)) {
            setGameState(GameState::HighScore);
            gfx_clear(Colour::Cream);
            return;
        }

    }
    else if (justPressed(START_BUTTON | SELECT_BUTTON)) {

        paused = !paused;

    }
    else if (paused && justPressed(B_BUTTON)) {

        setGameState(GameState::Title);
        gfx_clear(Colour::Cream);
        return;

    }

    if (!paused) {

        // The game speeds up with the score, but the screen does not: steps are taken as they fall due ..

        const uint16_t speed = Constants::Speed_Start + (score / Constants::Speed_Score);

        presses |= chgame.justPressedMask();
        uint16_t due = stepTime + (speed < Constants::Speed_Max ? speed : Constants::Speed_Max);

        for (; due >= Constants::FrameRate; due -= Constants::FrameRate) {
            updateGame(presses);
            presses = 0;
        }

        stepTime = due;

    }

    renderGame();

    if (paused) {

        renderPanel(72, 36);
        printCentred("Paused", 64, 51, Colour::Black);
        printCentred("Start: go on", 64, 61, Colour::Black);
        printCentred("B: give up", 64, 70, Colour::Black);

    }

}
