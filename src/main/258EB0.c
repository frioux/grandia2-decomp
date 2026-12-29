#include "common.h"

extern s32 njDrawFlags;
extern s32 thTexListFind(s32);
extern void __th_PolygonEntry(s32, s32, s32, s32, s32);

void njDrawTexture3DHExStart(s32 arg0) {
    s32 temp_a1;
    s32 temp_v1;

    temp_v1 = njDrawFlags;
    temp_a1 = temp_v1 | 0x40;
    njDrawFlags = temp_a1;
    if (arg0 == 1) {
        njDrawFlags = temp_v1 | 0xC0;
        return;
    }
    njDrawFlags = temp_a1 & 0xFFFFFF7F;
}

void func_00258EE8(s32 a, s32 b, s32 id, s32 c) {
    s32 entry = thTexListFind(id);

    if (entry != 0) {
        __th_PolygonEntry(entry, 0xB, a, b, c != 0 ? 2 : 0);
    }
}
