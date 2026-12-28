#include "OilPanic.h"

static constexpr int16_t Space_Width = 3;

static const uint8_t *letter(char c) {

    if (c < '!' || c > 'z') return nullptr;
    const uint8_t *glyph = Images::Font[c - '!'];
    return glyph[0] ? glyph : nullptr;

}

int16_t textWidth(const char *text) {

    int16_t width = 0;

    for (; *text; text++) {
        const uint8_t *image = letter(*text);
        width += image ? image[0] + 1 : Space_Width;
    }

    return width ? width - 1 : 0;

}

void print(const char *text, int16_t x, int16_t y, uint8_t colour) {

    for (; *text; text++) {

        const uint8_t *image = letter(*text);

        if (image) {
            glyph(x, y, image + 1, image[0], colour);
            x += image[0] + 1;
        }
        else {
            x += Space_Width;
        }

    }

}

void printCentred(const char *text, int16_t centre, int16_t y, uint8_t colour) {

    print(text, centre - textWidth(text) / 2, y, colour);

}

// Breaks lines between words.
void printWrapped(const char *text, int16_t x, int16_t y, int16_t width, uint8_t colour) {

    constexpr uint8_t Line_Height = 9;
    char line[40];

    while (*text) {

        uint8_t used = 0, keep = 0;                         // characters taken; and up to the last whole word

        while (text[used] && used < sizeof(line) - 1) {
            line[used] = text[used];
            line[++used] = 0;
            if (textWidth(line) > width) break;
            if (!text[used] || text[used] == ' ') keep = used;
        }

        if (keep == 0) keep = used;                         // a word longer than the line
        line[keep] = 0;
        print(line, x, y, colour);

        text += keep;
        while (*text == ' ') text++;
        y += Line_Height;

    }

}
