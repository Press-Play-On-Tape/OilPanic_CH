#pragma once
// Host stand-in for CHGfx: the framebuffer, and the drawing calls the game and
// the CHGame library make (main.cpp has their bodies). Drawing while a frame
// is being sent is an error.
#include "Arduino.h"

#define GFX_W 128
#define GFX_H 128
#define GFX_FB_STRIDE (GFX_W / 2)
extern uint8_t * const gfx_fb;                          // (an array on the board; here it has guards round it)
extern uint16_t gfx_pal[16];
void gfx_setPalette(const uint16_t *p, int n);
void gfx_clear(uint8_t c);
void gfx_pixel(int x, int y, uint8_t c);
void gfx_hline(int x, int y, int w, uint8_t c);
void gfx_vline(int x, int y, int h, uint8_t c);
void gfx_fillRect(int x, int y, int w, int h, uint8_t c);
void gfx_rect(int x, int y, int w, int h, uint8_t c);
void gfx_line(int x0, int y0, int x1, int y1, uint8_t c);
void gfx_scroll(int y0, int h, int dx, int dy, int fill);
void gfx_setClip(int x, int y, int w, int h);
void gfx_resetClip();
uint8_t *gfx_chunkScratch();
