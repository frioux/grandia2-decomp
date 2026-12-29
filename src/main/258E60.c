#include "common.h"

extern s32 njCurrentTextureNum;
extern s32 thTexListGetNum(s32);
extern void thPolygon3DTextureHEntry(s32, s32, s32, u64);
extern struct { u64 low : 7; u64 flag : 1; } njDrawFlags;

void njDrawTexture3DHExSetData(s32 a, s32 b) {
    thPolygon3DTextureHEntry(thTexListGetNum(njCurrentTextureNum), b, a, njDrawFlags.flag);
}
