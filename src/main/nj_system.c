/* Ninja's system calls: memory and shutting down. */
#include "ninja.h"

extern f32 thFadeAlpha;
extern void scePrintf(const char *format, ...);
extern s32 njReleaseTexture(NJS_TEXLIST *texlist);
extern NJS_TEXLIST *njCurrentTexList;
extern s32 njFadeEnabled;
extern s32 njFogEnabled;
extern void memFree(void *p);

void thSetFadeAlpha(f32 value) {
    thFadeAlpha = value;
}

void func_00258FB8(void) {
}

void njExitSystem(void) {
    scePrintf(STR_003FC418);
}

void njExitTexture(void) {
    if (njCurrentTexList != 0) {
        njReleaseTexture(njCurrentTexList);
    }
}

void njFadeDisable(void) {
    njFadeEnabled = 0;
}

void njFadeEnable(void) {
    njFadeEnabled = 1;
}

void njFlipFrameBuffer(void) {
    scePrintf(STR_003FC428);
}

void njFogDisable(void) {
    njFogEnabled = 0;
}

void njFogEnable(void) {
    njFogEnabled = 1;
}

void njForwardCameraPosition(void) {
    scePrintf(STR_003FC440);
}

f32 njFraction(f32 x) {
    return x - (s32)x;
}

void njFrameBufferBmp(void) {
    scePrintf(STR_003FC460);
}

void njFree(void *p) {
    scePrintf(STR_003FC478);
    memFree(p);
}

void njGarbageTexture(void) {
}

s32 thFogDensityFromDepth(void) {
    return 0xFF00;
}

void njGenerateFogTable(void) {
    scePrintf(STR_003FC480);
}

void njGenerateFogTable2(void) {
    scePrintf(STR_003FC498);
}

void njGenerateFogTable3(f32 *table) {
    table[0] = 0.2f;
    table[1] = 0.3f;
    table[2] = 0.5f;
}
