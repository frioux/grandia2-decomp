#include "common.h"

extern u32 njDrawFlags;
extern s32 njQuadGbix;
extern s32 njQuadColor;

void njQuadTextureStart(s32 mode) {
    njDrawFlags |= 1;
    if (mode == 1) {
        njDrawFlags |= 3;
    } else {
        njDrawFlags &= ~2;
    }
    njQuadGbix = -1;
    njQuadColor = 0x7FFFFFFF;
}
