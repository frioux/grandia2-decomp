#include "common.h"
#include "battle.h"

extern s32 btlHudHideFlags;

void func_001331D8(s32 on) {
    if (on == 0) {
        btlHudHideFlags |= 0x1000;
    } else {
        btlHudHideFlags &= 0xFFF;
    }
}
