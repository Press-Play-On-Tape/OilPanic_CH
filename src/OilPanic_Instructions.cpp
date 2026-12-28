#include "OilPanic.h"

// How to play: six pages, each acted out above the words. They turn by themselves,
// or with LEFT and RIGHT. The scenes are the Arduboy's.

static constexpr uint8_t Scene1_Length = 93;
static constexpr uint8_t Scene2_Length = 76;
static constexpr uint8_t Scene3_Length = 56;
static constexpr uint8_t Scene4_Length = 100;
static constexpr uint8_t Scene5_Length = 87;
static constexpr uint8_t Scene6_Length = 128;               // (frames, not steps)
static constexpr uint8_t Scene_Count = 6;

static constexpr uint8_t Step = 8;                          // frames to a step
static constexpr uint8_t Step_Fast = 4;                     // .. as the oil falls

static constexpr int16_t Words_X = 6, Words_Y = 70, Words_Width = 116;

static uint8_t scene;
static uint8_t counter;                                     // steps into it
static uint8_t dripTimer;
static Oil oil;

// Step by step: where everyone is, and which words to show (255: none).

static const XPosition scene1_PlayerXPosition[Scene1_Length] = {
    XPosition::Position_15_Oil, XPosition::Position_15_Oil, XPosition::Position_16, XPosition::Position_16,
    XPosition::Position_17, XPosition::Position_17, XPosition::Position_16, XPosition::Position_16,
    XPosition::Position_15_Oil, XPosition::Position_15_Oil, XPosition::Position_16, XPosition::Position_16,
    XPosition::Position_17, XPosition::Position_17, XPosition::Position_16, XPosition::Position_16,
    XPosition::Position_15_Oil, XPosition::Position_15_Oil, XPosition::Position_15_Oil, XPosition::Position_15_Oil,

    XPosition::Position_15_Oil, XPosition::Position_15_Oil, XPosition::Position_16, XPosition::Position_16,
    XPosition::Position_17, XPosition::Position_17, XPosition::Position_16, XPosition::Position_16,
    XPosition::Position_15_Oil, XPosition::Position_15_Oil, XPosition::Position_16, XPosition::Position_16,
    XPosition::Position_17, XPosition::Position_17, XPosition::Position_16, XPosition::Position_16,
    XPosition::Position_15_Oil, XPosition::Position_15_Oil, XPosition::Position_15_Oil, XPosition::Position_15_Oil,

    XPosition::Position_15_Oil, XPosition::Position_15_Oil, XPosition::Position_14, XPosition::Position_14,
    XPosition::Position_13, XPosition::Position_13, XPosition::Position_12, XPosition::Position_12,
    XPosition::Position_11, XPosition::Position_11, XPosition::Position_10_Oil, XPosition::Position_10_Oil,
    XPosition::Position_9, XPosition::Position_9, XPosition::Position_8, XPosition::Position_8,
    XPosition::Position_7, XPosition::Position_7, XPosition::Position_7, XPosition::Position_7,

    XPosition::Position_8, XPosition::Position_8, XPosition::Position_9, XPosition::Position_9,
    XPosition::Position_10_Oil, XPosition::Position_10_Oil, XPosition::Position_11, XPosition::Position_12,
    XPosition::Position_13, XPosition::Position_14, XPosition::Position_15_Oil, XPosition::Position_16,
    XPosition::Position_17, XPosition::Position_18, XPosition::Position_19, XPosition::Position_Tipping_RH,
    XPosition::Position_Tipping_RH, XPosition::Position_Tipping_RH, XPosition::Position_Tipping_RH, XPosition::Position_Tipping_RH,

    XPosition::Position_Tipping_RH, XPosition::Position_Tipping_RH, XPosition::Position_Tipping_RH, XPosition::Position_Tipping_RH,
    XPosition::Position_19, XPosition::Position_18, XPosition::Position_17, XPosition::Position_16,
    XPosition::Position_15_Oil, XPosition::Position_16, XPosition::Position_17, XPosition::Position_18,
};

static const YPosition scene1_DripYPosition[Scene1_Length] = {
    YPosition::None, YPosition::None, YPosition::None, YPosition::None,
    YPosition::StartDrip_00, YPosition::StartDrip_00, YPosition::StartDrip_00, YPosition::StartDrip_00,
    YPosition::StartDrip_01, YPosition::StartDrip_01, YPosition::StartDrip_01, YPosition::StartDrip_01,
    YPosition::Falling_04, YPosition::Falling_05, YPosition::Falling_06, YPosition::Falling_07,
    YPosition::Falling_08, YPosition::Falling_09, YPosition::None, YPosition::None,

    YPosition::None, YPosition::None, YPosition::None, YPosition::None,
    YPosition::StartDrip_00, YPosition::StartDrip_00, YPosition::StartDrip_00, YPosition::StartDrip_00,
    YPosition::StartDrip_01, YPosition::StartDrip_01, YPosition::StartDrip_01, YPosition::StartDrip_01,
    YPosition::Falling_04, YPosition::Falling_05, YPosition::Falling_06, YPosition::Falling_07,
    YPosition::Falling_08, YPosition::Falling_09, YPosition::None, YPosition::None,

    YPosition::None, YPosition::None, YPosition::None, YPosition::None,
    YPosition::StartDrip_00, YPosition::StartDrip_00, YPosition::StartDrip_00, YPosition::StartDrip_00,
    YPosition::StartDrip_01, YPosition::StartDrip_01, YPosition::StartDrip_01, YPosition::StartDrip_01,
    YPosition::Falling_04, YPosition::Falling_05, YPosition::Falling_06, YPosition::Falling_07,
    YPosition::Falling_08, YPosition::Falling_09, YPosition::Falling_10, YPosition::Falling_11,

    YPosition::Falling_12, YPosition::Falling_13, YPosition::Fire_00, YPosition::Fire_01,
    YPosition::Fire_02, YPosition::Fire_03, YPosition::Fire_04, YPosition::Fire_05,
    YPosition::Fire_06, YPosition::Fire_07, YPosition::None, YPosition::None,
    YPosition::None, YPosition::None, YPosition::None, YPosition::None,
    YPosition::None, YPosition::None, YPosition::None, YPosition::None,

    YPosition::None, YPosition::None, YPosition::None, YPosition::None,
    YPosition::None, YPosition::None, YPosition::None, YPosition::None,
    YPosition::None, YPosition::None, YPosition::None, YPosition::None,
};

static const uint8_t scene1_OilLevel[Scene1_Length] = {
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 1, 1,

    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 2, 2,

    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,

    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,

    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
};

static const uint8_t scene1_Instructions[Scene1_Length] = {
    255, 255, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,

    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    255, 255, 2, 2,

    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,

    2, 2, 255, 255,
    3, 3, 3, 3,
    3, 3, 3, 3,
    3, 3, 3, 3,
    3, 3, 3, 3,

    3, 3, 3, 3,
    3, 3, 3, 3,
    3, 3, 3, 3,
};

static const uint8_t scene2_CatcherXPosition[Scene2_Length] = {
    13, 12, 11, 10,
    9, 8, 7, 6,
    5, 4, 3, 2,
    1, 0, 0, 0,
    0, 0, 0, 1,

    2, 3, 4, 5,
    6, 7, 8, 9,
    10, 11, 12, 13,
    14, 15, 16, 17,
    18, 19, 20, 20,

    20, 20, 20, 20,
    20, 20, 20, 20,
    20, 20, 20, 20,
    20, 20, 20, 20,
    20, 20, 20, 20,

    20, 20, 20, 20,
    20, 20, 20, 20,
    20, 20, 20, 20,
    20, 20, 20, 20,
};

static const ThrowOil scene2_OilYPosition[Scene2_Length] = {
    ThrowOil::None, ThrowOil::None, ThrowOil::None, ThrowOil::None,
    ThrowOil::None, ThrowOil::None, ThrowOil::None, ThrowOil::None,
    ThrowOil::None, ThrowOil::None, ThrowOil::None, ThrowOil::None,
    ThrowOil::LH_Top, ThrowOil::LH_Middle, ThrowOil::LH_Bottom, ThrowOil::None,
    ThrowOil::None, ThrowOil::None, ThrowOil::None, ThrowOil::None,

    ThrowOil::None, ThrowOil::None, ThrowOil::None, ThrowOil::None,
    ThrowOil::None, ThrowOil::None, ThrowOil::None, ThrowOil::None,
    ThrowOil::None, ThrowOil::None, ThrowOil::None, ThrowOil::None,
    ThrowOil::LH_Top, ThrowOil::LH_Middle, ThrowOil::LH_Miss_Down_Start, ThrowOil::LH_Miss_Down_01,
    ThrowOil::LH_Miss_Down_02, ThrowOil::LH_Miss_Down_03, ThrowOil::LH_Miss_Down_04, ThrowOil::LH_Miss_Down_05,

    ThrowOil::LH_Miss_Down_06, ThrowOil::LH_Miss_Down_07, ThrowOil::LH_Miss_Down_08, ThrowOil::LH_Miss_Bottom_Start,
    ThrowOil::LH_Miss_Bottom_01, ThrowOil::LH_Miss_Bottom_02, ThrowOil::LH_Miss_Bottom_03, ThrowOil::LH_Miss_Bottom_End_Of_Splash,
    ThrowOil::LH_Miss_Bottom_05, ThrowOil::LH_Miss_Bottom_06, ThrowOil::LH_Miss_Bottom_07, ThrowOil::LH_Miss_Bottom_08,
    ThrowOil::LH_Miss_Bottom_End, ThrowOil::LH_Miss_Bottom_End, ThrowOil::LH_Miss_Bottom_End, ThrowOil::LH_Miss_Bottom_End,
    ThrowOil::LH_Miss_Bottom_End, ThrowOil::LH_Miss_Bottom_End, ThrowOil::LH_Miss_Bottom_End, ThrowOil::LH_Miss_Bottom_End,

    ThrowOil::LH_Miss_Up_Start, ThrowOil::LH_Miss_Up_01, ThrowOil::LH_Miss_Up_02, ThrowOil::LH_Miss_Up_03,
    ThrowOil::LH_Miss_Up_04, ThrowOil::LH_Miss_Up_05, ThrowOil::LH_Miss_Up_06, ThrowOil::LH_Miss_Up_07,
    ThrowOil::LH_Miss_Up_08, ThrowOil::LH_Miss_Up_NearlyEnd, ThrowOil::LH_Miss_Up_End, ThrowOil::LH_Miss_Up_End,
    ThrowOil::LH_Miss_Up_End, ThrowOil::LH_Miss_Up_End, ThrowOil::LH_Miss_Up_End, ThrowOil::LH_Miss_Up_End,
};

static const uint8_t scene2_YOffset[Scene2_Length] = {
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,

    0, 0, 0, 0,
    0, 0, 0, 0,
    2, 4, 6, 8,
    10, 12, 14, 16,
    18, 20, 22, 24,

    26, 28, 30, 32,
    34, 36, 38, 38,
    38, 38, 38, 36,
    34, 32, 30, 28,
    26, 24, 22, 20,

    18, 16, 14, 12,
    10, 8, 6, 4,
    2, 0, 0, 0,
    0, 0, 0, 0,
};

static const uint8_t scene2_Instructions[Scene2_Length] =   {
    255, 255, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,

    1, 1, 1, 1,
    1, 1, 1, 1,
    255, 255, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,

    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,

    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 255, 255,
};

static const uint8_t scene3_Instructions[Scene3_Length] =   {
    255, 255, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,

    1, 1, 1, 1,
    1, 1, 1, 1,
    255, 255, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,

    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 2, 2,
    2, 2, 255, 255,
};


// ----------------------------------------------------------------------------
//  Turning the pages ..
//
static void setScene(uint8_t value) {

    scene = value;
    counter = 0;
    dripTimer = 0;
    outdoorsYOffset = 0;
    throwOil = ThrowOil::None;
    oil.reset();
    catcher.reset();
    player.reset();

}

void instructions_Init() {

    setScene(0);

}


// ----------------------------------------------------------------------------
//  The words, and the foot of the page ..
//
static void renderWords(const char *words) {

    gfx_fillRect(0, 64, GFX_W, 64, Colour::Cream);
    gfx_hline(0, 64, GFX_W, Colour::Black);

    if (words) printWrapped(words, Words_X, Words_Y, Words_Width, Colour::Black);

    for (uint8_t i = 0; i < Scene_Count; i++) gfx_fillRect(46 + (i * 6), 121, 3, 3, i == scene ? Colour::Red : Colour::Grey);
    if (scene > 0) sprite4(Images::Arrow, 3, 118, nullptr, 256, SPR_FLIP_H);
    sprite4(Images::Arrow, 121, 118);
    print("A Play", 92, 118, Colour::Black);

}

// Look here: a frame that comes and goes.
static void renderPointer(int16_t x, int16_t y, int16_t w, int16_t h) {

    if ((frameCount / 12) % 2 == 0) {
        gfx_rect(x, y, w, h, Colour::Red);
        gfx_rect(x - 1, y - 1, w + 2, h + 2, Colour::Red);
    }

}


// ----------------------------------------------------------------------------
//  Scene 1: catching the drops ..
//
static void renderScene1() {

    player.setXPosition(scene1_PlayerXPosition[counter]);
    player.setOilLevel(scene1_OilLevel[counter]);
    oil.setYPosition(scene1_DripYPosition[counter]);
    oil.setX(2);

    renderIndoors(0);
    renderPlayer_Indoors(0);
    renderOil_Indoors(oil, 0);

    switch (scene1_Instructions[counter]) {
        case 1:     renderWords("Catch the drops before they hit the floor to gain points."); break;
        case 2:     renderWords("Failing to catch a drop will start a fire and cost you a life."); break;
        case 3:     renderWords("Empty the bucket by going outside. It does not need to be full for it to be emptied."); break;
        default:    renderWords(nullptr); break;
    }

}


// ----------------------------------------------------------------------------
//  Scene 2: emptying the bucket ..
//
static void renderScene2() {

    const bool throwing = (counter >= 12 && counter <= 15) || (counter >= 30 && counter <= 33);

    player.setXPosition(throwing ? XPosition::Position_Throwing_LH : XPosition::Position_Outside_LH);
    catcher.setX(scene2_CatcherXPosition[counter]);
    catcher.setDirection(counter < 20 ? Direction::Left : Direction::Right);
    throwOil = scene2_OilYPosition[counter];
    outdoorsYOffset = scene2_YOffset[counter];

    const int16_t y = -outdoorsYOffset;

    renderOutdoors(y);
    renderPlayer_Outdoors(y);
    renderThrowingOil(y);
    renderCatcher(y);
    renderBystanders(y);

    switch (scene2_Instructions[counter]) {
        case 1:     renderWords("Throw the oil to your colleague to gain points."); break;
        case 2:     renderWords("If he fails to catch the oil it will fall on the customers below and cost a life."); break;
        default:    renderWords(nullptr); break;
    }

}


// ----------------------------------------------------------------------------
//  Scene 3: the board on the wall ..
//
static void renderScene3() {

    if (frameCount % 4 == 0) catcher.update(999);

    renderIndoors(0);
    renderMap(0);
    renderPointer(81, 17, 20, 17);

    switch (scene3_Instructions[counter]) {
        case 1:     renderWords("Hanging on the garage wall is a map that shows your colleague's position."); break;
        case 2:     renderWords("Use it when you are emptying your bucket to decide which way to go."); break;
        default:    renderWords(nullptr); break;
    }

}


// ----------------------------------------------------------------------------
//  Scene 4: the drops, from outside ..
//
static void renderScene4() {

    if (++dripTimer == 80) {
        oil.setX(randomRange(0, 3));
        oil.setYPosition(YPosition::StartDrip_00);
        dripTimer = 0;
    }

    if (frameCount % 5 == 0) {
        catcher.update(100);
        oil.update();
    }

    renderOutdoors(0);
    renderOil_Outdoors(oil, 0);
    renderCatcher(0);
    renderPointer(44, 13, 41, 20);

    if (counter >= 2 && counter <= 40)  renderWords("Likewise when you are outside you can see drips forming inside.");
    else if (counter >= 43)             renderWords("Do not spend too long outside waiting for your colleague as you may cause a fire inside.");
    else                                renderWords(nullptr);

}


// ----------------------------------------------------------------------------
//  Scene 5: the lives ..
//
static void renderScene5() {

    const uint8_t misses = (counter / 8) % 2 == 0 ? Constants::Lives : 0;

    if (counter <= 42) {

        renderIndoors(0);
        if (counter >= 2 && counter <= 40) renderMisses_Indoors(misses, 0);
        renderWords(counter >= 2 && counter <= 40 ? "The game is over when you miss three oil drips inside or ..." : nullptr);

    }
    else {

        renderOutdoors(0);
        if (counter >= 45) renderMisses_Outdoors(misses, 0);
        renderWords(counter >= 45 ? "... tip the oil on three customers down below." : nullptr);

    }

}


// ----------------------------------------------------------------------------
//  Scene 6: ready? Three barrels, and they go ..
//
static void renderScene6() {

    gfx_clear(Colour::Cream);
    sprite4(Images::Ready, 23, 34);

    for (uint8_t i = 0; i < 3; i++) {
        if (counter < (Scene6_Length / 4) * (i + 1)) sprite4(Images::Barrel, 34 + (i * 22), 68);
    }

}


// ----------------------------------------------------------------------------
//  A frame ..
//
void instructions() {

    static const uint8_t lengths[Scene_Count] = { Scene1_Length, Scene2_Length, Scene3_Length, Scene4_Length, Scene5_Length, Scene6_Length };

    const uint8_t step = scene == 5 ? 1 : scene == 1 && counter > 32 ? Step_Fast : Step;
    bool next = justPressed(RIGHT_BUTTON);

    if (frameCount % step == 0 && ++counter == lengths[scene]) next = true;

    if (justPressed(A_BUTTON | START_BUTTON) || (next && scene == Scene_Count - 1)) {
        setGameState(GameState::PlayGame);
        gfx_clear(Colour::Cream);
        return;
    }

    if (next)                                           setScene(scene + 1);
    else if (justPressed(LEFT_BUTTON) && scene > 0)     setScene(scene - 1);

    switch (scene) {
        case 0: renderScene1(); break;
        case 1: renderScene2(); break;
        case 2: renderScene3(); break;
        case 3: renderScene4(); break;
        case 4: renderScene5(); break;
        case 5: renderScene6(); break;
    }

}
