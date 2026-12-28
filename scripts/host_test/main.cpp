// Plays Oil Panic on this computer (not the board): see run.sh. The game and the
// CHGame library's drawing, palette and saving are the real ones; only CHGfx (the
// screen), the buttons and the sound are stand-ins.
//
// An autopilot presses the buttons. Every frame it checks the game against its rules,
// and it stops on any undefined behaviour or drawing outside the screen.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <set>
#include <string>
#include <vector>
#include "src/OilPanic.h"
#include "CHGfx_internal.h"

uint32_t hostMicros = 0;
constexpr int FB = GFX_FB_STRIDE * GFX_H, GUARD = 4096, SCRATCH = 1024;
static uint8_t screen[GUARD + FB + GUARD] __attribute__((aligned(4)));
uint8_t * const gfx_fb = screen + GUARD;
uint16_t gfx_pal[16];
GfxClip gfx__clip = { 0, 0, GFX_W, GFX_H };
static uint32_t frames = 0;

static void fail(const std::string &what) { fprintf(stderr, "FAILED at frame %u: %s\n", frames, what.c_str()); exit(1); }
#define expect(ok, what) do { if (!(ok)) fail(what); } while (0)

// --- the screen ------------------------------------------------------------------------

void gfx_setPalette(const uint16_t *p, int n) { memcpy(gfx_pal, p, n * 2); }
void gfx_pixel(int x, int y, uint8_t c) {
    expect(c < 16, "a colour over 15");
    if (x < gfx__clip.x0 || y < gfx__clip.y0 || x >= gfx__clip.x1 || y >= gfx__clip.y1) return;
    uint8_t &b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
    b = (x & 1) ? (b & 0x0F) | (c << 4) : (b & 0xF0) | c;
}
void gfx_clear(uint8_t c) { memset(gfx_fb, c * 17, FB); }
void gfx_fillRect(int x, int y, int w, int h, uint8_t c) { for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) gfx_pixel(x + i, y + j, c); }
void gfx_hline(int x, int y, int w, uint8_t c) { gfx_fillRect(x, y, w, 1, c); }
void gfx_vline(int x, int y, int h, uint8_t c) { gfx_fillRect(x, y, 1, h, c); }
void gfx_rect(int x, int y, int w, int h, uint8_t c) { gfx_hline(x, y, w, c); gfx_hline(x, y + h - 1, w, c); gfx_vline(x, y, h, c); gfx_vline(x + w - 1, y, h, c); }
void gfx_line(int, int, int, int, uint8_t) { fail("gfx_line"); }
void gfx_scroll(int, int, int, int, int) { fail("gfx_scroll"); }
void gfx_resetClip() { gfx__clip = { 0, 0, GFX_W, GFX_H }; }
void gfx_setClip(int x, int y, int w, int h) {
    auto in = [](int v) { return (int16_t)(v < 0 ? 0 : v > 128 ? 128 : v); };
    gfx__clip = { in(x), in(y), in(x + w), in(y + h) };
}
static uint8_t scratch[SCRATCH + GUARD] __attribute__((aligned(4)));
uint8_t *gfx_chunkScratch() { return scratch; }
static void checkGuards() {
    static const uint8_t zero[GUARD] = {};
    expect(!memcmp(screen, zero, GUARD) && !memcmp(screen + GUARD + FB, zero, GUARD), "drew outside the screen's memory");
    expect(!memcmp(scratch + SCRATCH, zero, GUARD), "ran past the 1 KB scratch");
}

static int shotCount = 0;
static void shot(const std::string &name) {
    static std::set<std::string> taken;
    if (!taken.insert(name).second) return;
    shotCount++;
    FILE *f = fopen(("shots/" + name + ".ppm").c_str(), "wb");
    expect(f, "shots/ is missing");
    fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        uint8_t b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
        uint16_t c = gfx_pal[(x & 1) ? b >> 4 : b & 15];
        uint8_t rgb[3] = { (uint8_t)((c >> 12) * 17), (uint8_t)((c >> 7 & 15) * 17), (uint8_t)((c >> 1 & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
}

// --- the buttons -------------------------------------------------------------------------

static uint8_t nextButtons = 0;
uint8_t chgame_readButtons() { return nextButtons; }

// --- a frame -------------------------------------------------------------------------------

struct Was { uint16_t score; uint8_t in, out, level; ThrowOil thrown; bool over; };
static Was was;
static long games = 0, catches = 0, scored = 0, fires = 0, splashes = 0, best = 0, throwsLeft = 0, throwsRight = 0;
static bool checking = true;
static uint8_t flying = 0;

static void check() {
    int gained = score - was.score, caught = 0;
    expect(player.getOilLevel() <= 3, "more than three in the bucket");
    expect(static_cast<uint8_t>(player.getXPosition()) <= 24, "you are nowhere");
    expect(outdoorsYOffset <= 40 && outdoorsYOffset % 4 == 0, "the street view is adrift: " + std::to_string(outdoorsYOffset));
    if (throwOil == ThrowOil::None) expect(outdoorsYOffset == 0, "the street view did not come back: " + std::to_string(outdoorsYOffset));
    expect(gameOver == (livesIndoors == 0 || livesOutdoors == 0), "over with lives, or not without");
    expect(livesIndoors <= was.in && livesOutdoors <= was.out && was.in - livesIndoors <= 1 && was.out - livesOutdoors <= 1, "lives");
    if (player.getOilLevel() > was.level) caught = player.getOilLevel() - was.level;
    if (was.level > 0 && player.getOilLevel() == 0) {                 // emptied: it is on its way down
        expect(throwOil != ThrowOil::None, "emptied into nowhere");
        flying = was.level;
        (throwOil <= ThrowOil::LH_Miss_Up_End ? throwsLeft : throwsRight)++;
    }
    int landed = gained - caught;
    if (landed) { expect(landed == flying, "points for a throw: " + std::to_string(landed) + ", not " + std::to_string(flying)); scored++; flying = 0; }
    if (livesOutdoors < was.out) { expect(flying > 0, "a splash from nothing"); flying = 0; splashes++; }
    if (livesIndoors < was.in) fires++;
    if (was.over) expect(!caught && livesIndoors == was.in && livesOutdoors == was.out, "it went on after the end");
    catches += caught;
}

static void frame(uint8_t buttons) {
    was = { score, livesIndoors, livesOutdoors, player.getOilLevel(), throwOil, gameOver };
    GameState wasState = gameState; frames++; hostMicros += 20000 + rand() % 7; nextButtons = buttons;
    chgame.frameCount++; chgame.pollButtons();
    pal::tick(); audio::update(); cookie.flush();
    game_Loop();
    checkGuards();
    for (int i = 0; i < FB; i++) expect((gfx_fb[i] & 15) != 15 && gfx_fb[i] >> 4 != 15, "colour 15 on the screen");
    pal::commit();
    if (checking && gameState == GameState::PlayGame && wasState == GameState::PlayGame) check();
}
static void press(uint8_t b) { frame(b); frame(0); }
static void idle(int n) { while (n--) frame(0); }

// --- the autopilot -----------------------------------------------------------------------------

static int skill = 0;                                                 // 0 hopeless, 1 careless, 2 careful

static uint8_t pilot() {
    if (frames % 2) return 0;
    if (skill == 0) { switch (rand() % 12) { case 0: return LEFT_BUTTON; case 1: return RIGHT_BUTTON; case 2: return B_BUTTON; } return 0; }

    int here = static_cast<int>(player.getXPosition()), next = -1, soonest = -1;
    for (int i = 0; i < Constants::Number_Of_Oils; i++) {              // the drop nearest the floor
        const Oil &o = oils.getOil(i); int y = static_cast<int>(o.getYPosition());
        if (o.getYPosition() <= YPosition::Falling_11 && y > soonest) { soonest = y; next = static_cast<int>(o.getXPosition()); }
    }
    if (isOutside(player.getXPosition())) {
        bool left = here < 5;
        if (player.getOilLevel() && (skill == 1 ? rand() % 40 == 0 : catcher.isCatching(left ? Direction::Left : Direction::Right))) return left ? LEFT_BUTTON : RIGHT_BUTTON;
        if (player.getOilLevel() == 0 || (skill == 2 && soonest >= 7 && player.getOilLevel() < 3)) return left ? RIGHT_BUTTON : LEFT_BUTTON;
        return 0;
    }
    if (player.getOilLevel() == 3 || (skill == 2 && player.getOilLevel() == 2 && soonest < 1)) return here <= 12 ? LEFT_BUTTON : RIGHT_BUTTON;
    if (next < 0) return 0;
    return next < here ? LEFT_BUTTON : next > here ? RIGHT_BUTTON : 0;
}

static void takeShots() {
    static int n = 0;
    if (throwOil == ThrowOil::LH_Middle) shot("play_throw_left");
    if (throwOil == ThrowOil::RH_Middle) shot("play_throw_right");
    if (throwOil == ThrowOil::LH_Miss_Down_05) shot("play_falling");
    if (throwOil == ThrowOil::LH_Miss_Bottom_02) shot("play_splash_left");
    if (throwOil == ThrowOil::RH_Miss_Bottom_02) shot("play_splash_right");
    if (player.getXPosition() == XPosition::Position_Tipping_LH && player.getOilLevel()) shot("play_tip_left");
    if (player.getXPosition() == XPosition::Position_Tipping_RH && player.getOilLevel()) shot("play_tip_right");
    if (player.getXPosition() == XPosition::Position_Outside_RH && player.getOilLevel()) shot("play_outside_right");
    for (int i = 0; i < Constants::Number_Of_Oils; i++) if (oils.getOil(i).getYPosition() == YPosition::Fire_03) shot("play_fire");
    if (player.getOilLevel() == 3 && !isOutside(player.getXPosition())) shot("play_full");
    if (score == 2 && player.getXPosition() == XPosition::Position_12 && throwOil == ThrowOil::None) shot("play");
    if (n++ == 60) shot("play_start");
}

static void wholeGame(long limit) {
    long f = 0;
    while (!gameOver && f++ < limit) { frame(pilot()); takeShots(); }
    if (!gameOver) {                                                  // a good player: enough of that, let it burn
        while (!gameOver) { frame(0); expect(f++ < limit + 40000, "it never ends"); }
    }
    idle(60); shot(livesIndoors ? "over_outdoors" : "over_indoors");
    best = std::max<long>(best, score); games++;
}

int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 60;
    srand(3);
    pal::init(Palettes::Splash); pal::setCycling(false); game_Setup();

    // The splash, then the title.
    for (int i = 0; i < 48; i++) { frame(0); if (i % 12 == 6) shot("splash_" + std::to_string(i / 12)); }
    press(A_BUTTON); expect(gameState == GameState::Title, "the title");
    seedRandom(12345);
    for (int i = 0; i < 260; i++) { frame(0); if (i == 40) shot("title"); if (i == 170) shot("title_drop"); if (i % 20 == 5) shot("title_" + std::to_string(i)); }

    // The sound setting is saved.
    press(DOWN_BUTTON); expect(!cookie.data.sound, "sound off"); idle(2); shot("title_sound_off");
    cookie.load(); expect(!cookie.data.sound, "sound off, saved"); press(UP_BUTTON); expect(cookie.data.sound, "sound on");

    // The scores, with none made.
    press(B_BUTTON); expect(gameState == GameState::HighScore, "the scores"); idle(60); shot("scores");
    press(A_BUTTON); expect(gameState == GameState::Title, "back from the scores");

    // How to play: every page by itself, to the game; then paged both ways.
    checking = false;
    press(A_BUTTON); expect(gameState == GameState::Instructions, "how to play");
    int f = 0; while (gameState == GameState::Instructions) { frame(0); if (++f % 70 == 30) shot("rules_" + std::to_string(1000 + f)); expect(f < 6000, "stuck in the rules"); }
    expect(gameState == GameState::PlayGame, "the rules lead to the game");
    checking = true;
    press(START_BUTTON); idle(3); shot("paused");
    uint16_t still = score; auto x = player.getXPosition(); for (int i = 0; i < 500; i++) frame(rand() % 2 ? LEFT_BUTTON : 0); expect(score == still && player.getXPosition() == x && livesIndoors == 3, "paused, but it went on");
    press(START_BUTTON); idle(30); press(SELECT_BUTTON); press(B_BUTTON); expect(gameState == GameState::Title, "given up");
    press(A_BUTTON);
    for (int i = 0; i < 5; i++) { idle(30); press(RIGHT_BUTTON); } idle(5); shot("ready");
    for (int i = 0; i < 6; i++) { press(LEFT_BUTTON); idle(100); } expect(gameState == GameState::Instructions, "the first page");
    press(A_BUTTON); expect(gameState == GameState::PlayGame, "A plays");

    for (int g = 0; g < n; g++) {
        skill = g % 3; wholeGame(skill == 2 ? 30000 : 60000);
        uint16_t made = score; bool top = made > 0 && made >= cookie.data.entries[2].score;
        press(A_BUTTON); expect(gameState == GameState::HighScore, "to the scores");
        if (top) {
            idle(3); shot("name"); int at = -1;
            for (int i = 2; i >= 0; i--) if (cookie.data.entries[i].name[0] == '?') at = i;
            expect(at >= 0 && cookie.data.entries[at].score == made, "its place");
            press(A_BUTTON); expect(cookie.data.entries[at].name[0] == '?', "A with no name");
            press(DOWN_BUTTON); press(UP_BUTTON); press(UP_BUTTON); press(RIGHT_BUTTON); press(DOWN_BUTTON); press(A_BUTTON);
            for (int i = 0; i < 40; i++) frame(UP_BUTTON); frame(0); shot("name_part"); press(A_BUTTON);
            Cookie::Data d = cookie.data; idle(3); cookie.data = Cookie::Data(); cookie.load();
            expect(!memcmp(d.entries, cookie.data.entries, sizeof d.entries), "the scores, saved");
            expect(d.entries[at].name[0] == 'B' && d.entries[at].name[1] == 'Z' && d.entries[at].name[2] > 'A', "the name");
        }
        for (int i = 0; i < 2; i++) expect(cookie.data.entries[i].score >= cookie.data.entries[i + 1].score, "the scores' order");
        idle(60); shot("scores_made"); press(A_BUTTON); expect(gameState == GameState::Title, "the title again");
        press(A_BUTTON); press(A_BUTTON); expect(gameState == GameState::PlayGame, "another game");
    }

    // At full speed, and with a score of four figures.
    for (int g = 0; g < 12; g++) { skill = 1 + g % 2; score = g < 6 ? 960 : 1500; wholeGame(20000); shot("over_fast"); press(A_BUTTON); idle(60); if (gameState != GameState::Title) { while (gameState == GameState::HighScore) { press(UP_BUTTON); press(A_BUTTON); idle(55); } } press(A_BUTTON); press(A_BUTTON); }

    // Clearing the scores.
    press(START_BUTTON); press(B_BUTTON); press(B_BUTTON); for (int i = 0; i < 60; i++) frame(SELECT_BUTTON); shot("scores_clearing"); expect(cookie.data.entries[0].score, "cleared too soon");
    for (int i = 0; i < 60; i++) frame(SELECT_BUTTON); expect(!cookie.data.entries[0].score, "not cleared");

    expect(scored && fires && splashes && throwsLeft && throwsRight, "something never happened");
    printf("%ld games (best %ld): %ld drops caught, %ld thrown left, %ld right, %ld of them caught, %ld fires, %ld splashes. %u frames, %d shots. Save %zu of %d bytes\n",
           games, best, catches, throwsLeft, throwsRight, scored, fires, splashes, frames, shotCount, sizeof(Cookie::Data), save::MAX_DATA);
}
