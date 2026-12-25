#include "common.h"
#include "battle.h"

extern s32 D_0016F668;

void func_001331D8(s32 on) {
    if (on == 0) {
        D_0016F668 |= 0x1000;
    } else {
        D_0016F668 &= 0xFFF;
    }
}
