#include "common.h"

extern f32 D_002E7180;
extern char D_003FC418[];
extern void scePrintf(char *);
extern void njReleaseTexture(s32);
extern s32 njCurrentTexList;

void func_00258FA8(f32 value) {
    D_002E7180 = value;
}

void func_00258FB8(void) {
}

void njExitSystem(void) {
    scePrintf(D_003FC418);
}

void func_00258FD0(void) {
    if (njCurrentTexList != 0) {
        njReleaseTexture(njCurrentTexList);
    }
}
