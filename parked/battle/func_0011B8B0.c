/* Parked: score 620 (levers). */
#include "common.h"

extern s32 D_16D298[];
extern s32 D_16CC98[][32];

s32 func_0011B8B0(void) {
    s32 i;
    s32 j;
    s32 *p;
    for (i = 0; i < 12; i++) {
        D_16D298[i] = 0;
        do {
        }
        while (0);
        p = D_16CC98[i];
        for (j = 15; j >= 0; j--) {
            *(p++) = 0;
        }
    }
}
