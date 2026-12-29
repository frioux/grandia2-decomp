#include "common.h"

extern s32 *D_00238ED8;
extern s32 D_00238EDC;
extern s32 D_00238EE4;

void MapPolyGridClear(void) {
    s32 i;
    s32 *p = D_00238ED8;

    for (i = 0; i < 0x16C8; i++) {
        *p++ = 0;
    }
    D_00238EE4 = D_00238EDC;
}
