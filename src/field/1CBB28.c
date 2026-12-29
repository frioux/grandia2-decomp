#include "common.h"

extern s32 D_00238A6C;
extern s32 D_00238A70;

void func_001CBB28(void) {
    D_00238A6C = 0;
}

void PartyFootstepSetSound(s32 arg0) {
    D_00238A70 = arg0 + 0x3E8;
}
