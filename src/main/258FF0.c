#include "common.h"

extern s32 njFadeEnabled;

void njFadeDisable(void) {
    njFadeEnabled = 0;
}

void njFadeEnable(void) {
    njFadeEnabled = 1;
}
