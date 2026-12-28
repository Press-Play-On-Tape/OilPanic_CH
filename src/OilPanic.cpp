#include "OilPanic.h"

GameState gameState = GameState::Splash;
uint16_t frameCount = 0;

void setGameState(GameState state) {

    gameState = state;
    frameCount = 0;

    switch (state) {
        case GameState::Splash:         break;
        case GameState::Title:          title_Init(); break;
        case GameState::Instructions:   instructions_Init(); break;
        case GameState::PlayGame:       playGame_Init(); break;
        case GameState::HighScore:      highScore_Init(); break;
    }

}

void game_Setup() {

    cookie.load();
    Sound::begin();

}

void game_Loop() {

    if (frameCount < 0xFFFF) frameCount++;

    switch (gameState) {
        case GameState::Splash:         splashScreen(); break;
        case GameState::Title:          title(); break;
        case GameState::Instructions:   instructions(); break;
        case GameState::PlayGame:       playGame(); break;
        case GameState::HighScore:      highScore(); break;
    }

}
