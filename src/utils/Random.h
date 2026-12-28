#pragma once

#include <stdint.h>

void seedRandom(uint32_t seed);
uint8_t randomRange(uint8_t from, uint8_t to);          // from <= n < to
