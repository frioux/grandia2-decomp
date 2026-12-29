#include "common.h"

extern s32 *gMapPolyGrid;
extern s32 gMapPolyGridPoolBase;
extern s32 gMapPolyGridPoolTop;

void MapPolyGridClear(void) {
    s32 i;
    s32 *p = gMapPolyGrid;

    for (i = 0; i < 0x16C8; i++) {
        *p++ = 0;
    }
    gMapPolyGridPoolTop = gMapPolyGridPoolBase;
}
