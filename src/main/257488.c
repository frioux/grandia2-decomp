#include "common.h"

extern char D_003FC048[];
extern void scePrintf(char *);
extern char D_003FC068[];
extern char D_003FC080[];
extern char D_003FC098[];
extern f32 D_002E71B8;
extern f32 D_002E71BC;
extern f32 D_002E71C0;
extern s32 D_002E71A8;
extern f32 D_002E71AC;
extern s32 D_002E71B0;
extern f32 D_002E71D0;
extern f32 D_002E71D4;
extern f32 D_002E71D8;
extern f32 D_002E71C4;
extern f32 D_002E71C8;
extern f32 D_002E71CC;
extern f32 D_002E71DC;
extern f32 D_002E71E0;
extern f32 D_002E7384;
extern f32 D_002E7388;
extern f32 D_002E738C;

void njCnkMotionTransformZXY(void) {
    scePrintf(D_003FC048);
}

void njCnkMotionTranslate(void) {
    scePrintf(D_003FC068);
}

void njCnkPreLightModel(void) {
    scePrintf(D_003FC080);
}

void njCnkPreLightObject(void) {
    scePrintf(D_003FC098);
}

void func_002574C8(f32 fparg0, f32 fparg1, f32 fparg2) {
    D_002E71B8 = fparg0;
    D_002E71BC = fparg1;
    D_002E71C0 = fparg2;
}

void func_002574E8(s32 arg0, s32 arg1, f32 fparg0) {
    D_002E71A8 = arg0;
    D_002E71AC = fparg0;
    D_002E71B0 = arg1;
}

void njCnkSetEasyLight(f32 fparg0, f32 fparg1, f32 fparg2) {
    D_002E71D0 = fparg0;
    D_002E71D4 = fparg1;
    D_002E71D8 = fparg2;
}

void njCnkSetEasyLightColor(f32 fparg0, f32 fparg1, f32 fparg2) {
    D_002E71C4 = fparg0;
    D_002E71C8 = fparg1;
    D_002E71CC = fparg2;
}

void njCnkSetEasyLightIntensity(f32 fparg0, f32 fparg1) {
    D_002E71DC = fparg0;
    D_002E71E0 = fparg1;
}

void njCnkSetEasyMultiAmbient(f32 fparg0, f32 fparg1, f32 fparg2) {
    D_002E7384 = fparg0;
    D_002E7388 = fparg1;
    D_002E738C = fparg2;
}
