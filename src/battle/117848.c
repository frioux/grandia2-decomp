#include "common.h"
#include "battle.h"

extern s32 btlFade[];

void BtlFadeStart(s32 a, s32 b, s32 c, s32 d) {
    btlFade[0] = a;
    btlFade[4] = c;
    btlFade[2] = d;
    btlFade[3] = b;
    btlFade[1] = 0;
}

void BtlFadeUpdate(void) {
    if (btlFade[1] < btlFade[2]) {
        btlFade[1]++;
    }
}
