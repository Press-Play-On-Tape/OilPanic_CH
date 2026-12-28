#include "Random.h"

static uint32_t state = 2463534242UL;                   // (xorshift32: never 0)

void seedRandom(uint32_t seed) {

    if (seed) state = seed;

}

uint8_t randomRange(uint8_t from, uint8_t to) {

    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return from + (state >> 8) % (to - from);

}
