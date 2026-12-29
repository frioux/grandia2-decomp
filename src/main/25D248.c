#include "common.h"

extern void thTexSetFormat(s32 *, s32, s32, s32);

void njSetTextureInfo(s32 *out, s32 first, s32 b, s32 c, s32 d) {
    *out = first;
    thTexSetFormat(out + 1, b, c, d);
}
