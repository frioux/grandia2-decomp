#include "common.h"

extern void thPolygon3DTextureEntry(s32, s32, s32, s32);
extern s32 thTexListGetNum(s32);
extern s32 njCurrentTextureNum;
extern s32 njDrawFlags;
extern void thPolygon3DTextureHEntry(s32, s32, s32, s32);

void njDrawTexture3D(s32 arg0, s32 arg1, s32 arg2) {
    thPolygon3DTextureEntry(thTexListGetNum(njCurrentTextureNum), arg1, arg0, arg2);
}

void njDrawTexture3DExEnd(void) {
    njDrawFlags &= 0xFFFFFFFB;
}

void njDrawTexture3DExSetData(s32 arg0, s32 arg1) {
    thPolygon3DTextureEntry(thTexListGetNum(njCurrentTextureNum), arg1, arg0, ((s32) njDrawFlags >> 3) & 1);
}

void njDrawTexture3DExStart(s32 arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v0 = njDrawFlags;
    temp_v1 = temp_v0 | 4;
    njDrawFlags = temp_v1;
    if (arg0 != 0) {
        njDrawFlags = temp_v0 | 0xC;
        return;
    }
    njDrawFlags = temp_v1 & 0xFFFFFFF7;
}

void njDrawTexture3DH(s32 arg0, s32 arg1, s32 arg2) {
    thPolygon3DTextureHEntry(thTexListGetNum(njCurrentTextureNum), arg1, arg0, arg2);
}

void njDrawTexture3DHExEnd(void) {
    njDrawFlags &= 0xFFFFFFBF;
}
