#include "common.h"

extern u32 D_002E74F8;
extern s32 D_002E74FC;
extern s32 D_002E7500;

void njQuadTextureStart(s32 mode) {
    D_002E74F8 |= 1;
    if (mode == 1) {
        D_002E74F8 |= 3;
    } else {
        D_002E74F8 &= ~2;
    }
    D_002E74FC = -1;
    D_002E7500 = 0x7FFFFFFF;
}
