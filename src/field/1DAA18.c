#include "common.h"

extern void SndFree(s32);
extern s32 D_00238D58[];
extern s32 D_00238D98[];

/* Frees the sound in the slot, if there is one. */
void func_001DAA18(s32 slot) {
    s32 *sound = &D_00238D58[slot];

    if (*sound != -1) {
        SndFree(*sound);
        *sound = -1;
    }
}

void func_001DAA68(s32 slot) {
    s32 *sound = &D_00238D98[slot];

    if (*sound != -1) {
        SndFree(*sound);
        *sound = -1;
    }
}
