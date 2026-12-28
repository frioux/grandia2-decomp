#include "common.h"

extern s32 D_002E74F8;

void njDrawPolygon3DExStart(s32 arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v0 = D_002E74F8;
    temp_v1 = temp_v0 | 0x10;
    D_002E74F8 = temp_v1;
    if (arg0 != 0) {
        D_002E74F8 = temp_v0 | 0x30;
        return;
    }
    D_002E74F8 = temp_v1 & 0xFFFFFFDF;
}
