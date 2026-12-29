#include "common.h"

extern u32 gMapPolyGridPoolTop;
extern u32 gMapPolyGridPoolEnd;

s32 MapPolyGridAlloc(void) {
    u32 p = gMapPolyGridPoolTop;
    u32 n = p + 0x60;
    if (n >= gMapPolyGridPoolEnd) {
        return 0;
    }
    gMapPolyGridPoolTop = n;
    return p;
}
