#include "common.h"

extern void SndFree(s32);
extern s8 D_00238D58;
extern s8 D_00238D98;

void func_001DAA18(s32 arg0) {
    s32 *temp_s0;
    s32 temp_a0;
    temp_s0 = (arg0 * 4) + (&D_00238D58);
    temp_a0 = *temp_s0;
    if (temp_a0 != (-1)) {
        SndFree(temp_a0);
        *temp_s0 = -1;
    }
}

void func_001DAA68(s32 arg0) {
    s32 *temp_s0;
    s32 temp_a0;
    temp_s0 = (arg0 * 4) + (&D_00238D98);
    temp_a0 = *temp_s0;
    if (temp_a0 != (-1)) {
        SndFree(temp_a0);
        *temp_s0 = -1;
    }
}
