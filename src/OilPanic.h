#pragma once

#include <CHGame.h>
#include <CHGfx.h>
#include <stdint.h>

#include "entities/Catcher.h"
#include "entities/Oils.h"
#include "entities/Player.h"
#include "images/Sprites.h"
#include "sounds/Sound.h"
#include "utils/Constants.h"
#include "utils/Cookie.h"
#include "utils/Enums.h"
#include "utils/Palettes.h"
#include "utils/Random.h"


// --- the game (OilPanic.cpp) ----------------------------------------------------------

extern GameState gameState;
extern uint16_t frameCount;                         // since the screen began

extern Player player;
extern Catcher catcher;
extern Oils oils;
extern ThrowOil throwOil;                           // the oil on its way down to your colleague, or the street
extern uint8_t outdoorsYOffset;                     // how far the street view has followed it down
extern uint16_t score;
extern uint8_t livesIndoors, livesOutdoors;
extern bool gameOver;

void game_Setup();
void game_Loop();                                   // a frame: updates it and draws it
void setGameState(GameState state);

static inline bool justPressed(uint8_t button)      { return chgame.justPressed(button); }
static inline bool isOutside(XPosition x)           { return x <= XPosition::Position_Outside_LH || x >= XPosition::Position_Outside_RH; }


// --- the screens: each has a start, and a frame ----------------------------------------------

void splashScreen();
void title_Init();
void title();
void instructions_Init();
void instructions();
void playGame_Init();
void playGame();
void highScore_Init();
void highScore();


// --- drawing the game (OilPanic_RenderGame.cpp) --------------------------------------------------
// The outdoors goes first: what is above its top is drawn over by the indoors.

void renderOutdoors(int16_t y);                     // y: its top, less how far it has followed the oil
void renderPlayer_Outdoors(int16_t y);
void renderThrowingOil(int16_t y);
void renderCatcher(int16_t y);
void renderBystanders(int16_t y);
void renderOil_Outdoors(const Oil &oil, int16_t y);
void renderMisses_Outdoors(uint8_t misses, int16_t y);

void renderIndoors(int16_t y);
void renderPlayer_Indoors(int16_t y);
void renderMap(int16_t y);                          // the board on the wall
void renderOil_Indoors(const Oil &oil, int16_t y);
void renderMisses_Indoors(uint8_t misses, int16_t y);
void renderScore(int16_t y);


// --- words (OilPanic_Text.cpp), in the font of art/Font.png -----------------------------------------

int16_t textWidth(const char *text);
void print(const char *text, int16_t x, int16_t y, uint8_t colour);
void printCentred(const char *text, int16_t centre, int16_t y, uint8_t colour);
void printWrapped(const char *text, int16_t x, int16_t y, int16_t width, uint8_t colour);
