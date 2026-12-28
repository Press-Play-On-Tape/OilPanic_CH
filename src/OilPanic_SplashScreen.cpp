#include "OilPanic.h"


// ----------------------------------------------------------------------------
//  The Press Play On Tape splash: Regicide's pictures (art/Splash_*.png),
//  animation and palette (Palettes::Splash, loaded in setup()). The game's
//  palette comes in when it is left.
//
void splashScreen() {

    constexpr int16_t CentreY = 32;
    constexpr uint8_t Step = 12;                            // frames of each of its four steps
    constexpr uint8_t Before = 32;                          // a moment before a button can skip it

    gfx_clear(0);

    if (frameCount > Before && justPressed(A_BUTTON | B_BUTTON | START_BUTTON | SELECT_BUTTON)) {

        seedRandom(micros());
        pal::init(Palettes::Game);
        pal::setCycling(false);
        setGameState(GameState::Title);
        return;                                             // a black frame, in the game's colours

    }

    sprite4(Images::Splash_PPOT, 32, CentreY + 17);

    const uint8_t step = (chgame.frameCount / Step) % 4;

    if (step < 2) sprite4(Images::Splash_Arrow, 91, CentreY + 25);

    // The tape's reels turn: the dot goes round, the spindle comes and goes.

    if (step > 0) gfx_pixel(52, CentreY + 29 + step, Palettes::SplashColour::White);
    if (step == 1 || step == 3) sprite4(Images::Splash_Spindle, 45, CentreY + 28);

}
