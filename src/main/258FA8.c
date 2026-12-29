#include "common.h"

extern f32 thFadeAlpha;
extern char D_003FC418[];
extern void scePrintf(char *);
extern void njReleaseTexture(s32);
extern s32 njCurrentTexList;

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
