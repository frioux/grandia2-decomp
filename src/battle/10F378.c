#include "common.h"
#include "battle.h"

extern s32 D_0016C330[];
extern s32 D_0016C328;

void func_0010F378(void) {
    s32 i;
    s32 *p = D_0016C330;

    for (i = 0x1FF; i >= 0; i--) {
        *p++ = 0;
    }
    D_0016C328 = 0;
}
