#include "common.h"

extern s32 njQuadColor;
extern s32 njQuadGbix;

void njSetQuadTextureColor(u32 arg0) {
    njQuadColor = ((arg0 >> 1) & 0xFF000000) | (arg0 & 0xFFFFFF);
}

void njSetQuadTextureG(s32 arg0, u32 arg1) {
    njQuadGbix = arg0;
    njQuadColor = ((arg1 >> 1) & 0xFF000000) | (arg1 & 0xFFFFFF);
}
