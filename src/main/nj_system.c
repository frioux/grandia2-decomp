/* Ninja's system calls: memory and shutting down. */
#include "common.h"

extern f32 thFadeAlpha;
extern char D_003FC418[];
extern void scePrintf(const char *format, ...);
extern void njReleaseTexture(s32);
extern s32 njCurrentTexList;
extern s32 njFadeEnabled;
extern char D_003FC428[];
extern s32 njFogEnabled;
extern char D_003FC440[];
extern char D_003FC460[];
extern void memFree(s32);
extern s32 D_003FC478;
extern char D_003FC480[];
extern char D_003FC498[];

void thSetFadeAlpha(f32 value) {
    thFadeAlpha = value;
}

void func_00258FB8(void) {
}

void njExitSystem(void) {
    scePrintf(D_003FC418);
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
    scePrintf(D_003FC428);
}

void njFogDisable(void) {
    njFogEnabled = 0;
}

void njFogEnable(void) {
    njFogEnabled = 1;
}

void njForwardCameraPosition(void) {
    scePrintf(D_003FC440);
}

f32 njFraction(f32 x) {
    return x - (s32)x;
}

void njFrameBufferBmp(void) {
    scePrintf(D_003FC460);
}

void njFree(s32 arg0) {
    scePrintf(&D_003FC478);
    memFree(arg0);
}

void njGarbageTexture(void) {
}

s32 thFogDensityFromDepth(void) {
    return 0xFF00;
}

void njGenerateFogTable(void) {
    scePrintf(D_003FC480);
}

void njGenerateFogTable2(void) {
    scePrintf(D_003FC498);
}

void njGenerateFogTable3(void *arg0) {
    *((f32 *) (((u8 *) arg0) + 0)) = 0.2f;
    *((f32 *) (((u8 *) arg0) + 4)) = 0.3f;
    *((f32 *) (((u8 *) arg0) + 8)) = 0.5f;
}
