#include "common.h"

extern s32 D_16D298[];
extern s32 D_16CC98[][32];

void func_0011B8B0(void) {
    s32 *loaded = D_16D298;
    s32 *slot;
    s32 i;
    s32 j;

    for (i = 0; i < 12; i++) {
        *loaded++ = 0;
        slot = D_16CC98[i];
        for (j = 0; j < 16; j++) {
            *slot++ = 0;
        }
    }
}
