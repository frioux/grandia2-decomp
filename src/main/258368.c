#include "common.h"

extern s32 njDrawFlags;

void njDrawPolygon3DExStart(s32 arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v0 = njDrawFlags;
    temp_v1 = temp_v0 | 0x10;
    njDrawFlags = temp_v1;
    if (arg0 != 0) {
        njDrawFlags = temp_v0 | 0x30;
        return;
    }
    njDrawFlags = temp_v1 & 0xFFFFFFDF;
}
