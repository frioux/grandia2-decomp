#include "common.h"

extern s32 njCurrentTextureNum, thPolygon3DSortPos;
extern s32 thTexListGetNum(s32);
extern void thPolygon3DAdd(s32, s32 *, s32, s32, s32, s32);

void thPolygon3DPoint3ColEntry(s32 *a, s32 b, s32 flags) {
    s32 r;
    s32 bit = 0;

    if (flags & 0x40) {
        bit = 1;
    }
    if (flags < 0) {
        r = thTexListGetNum(njCurrentTextureNum);
    } else {
        r = 0;
    }
    {
        s32 mode = (flags & 0x20) ? 4 : 2;

        thPolygon3DSortPos = *a;
        thPolygon3DAdd(r, a, b, bit, mode, 3);
    }
}
