#pragma once
// Host stand-in: Arduino.h for the game and the CHGame library.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern uint32_t hostMicros;
inline uint32_t micros() { return hostMicros; }
inline uint32_t millis() { return hostMicros / 1000; }
