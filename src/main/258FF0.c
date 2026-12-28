#include "common.h"

extern s32 D_002E7178;

void njFadeDisable(void) {
    D_002E7178 = 0;
}

void njFadeEnable(void) {
    D_002E7178 = 1;
}
