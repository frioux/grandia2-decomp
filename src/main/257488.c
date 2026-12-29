#include "common.h"

extern char D_003FC048[];
extern void scePrintf(char *);
extern char D_003FC068[];
extern char D_003FC080[];
extern char D_003FC098[];
extern f32 D_002E71B8;
extern f32 D_002E71BC;
extern f32 D_002E71C0;
extern s32 njCnkShapeMotion;
extern f32 njCnkShapeFrame;
extern s32 njCnkShapeMotionArg;
extern f32 njCnkEasyLightX;
extern f32 njCnkEasyLightY;
extern f32 njCnkEasyLightZ;
extern f32 njCnkEasyLightColorR;
extern f32 njCnkEasyLightColorG;
extern f32 njCnkEasyLightColorB;
extern f32 njCnkEasyLightIntensity;
extern f32 njCnkEasyLightAmbientIntensity;
extern f32 njCnkEasyMultiAmbientR;
extern f32 njCnkEasyMultiAmbientG;
extern f32 njCnkEasyMultiAmbientB;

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

void njCnkSetShapeMotion(s32 arg0, s32 arg1, f32 fparg0) {
    njCnkShapeMotion = arg0;
    njCnkShapeFrame = fparg0;
    njCnkShapeMotionArg = arg1;
}

void njCnkSetEasyLight(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkEasyLightX = fparg0;
    njCnkEasyLightY = fparg1;
    njCnkEasyLightZ = fparg2;
}

void njCnkSetEasyLightColor(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkEasyLightColorR = fparg0;
    njCnkEasyLightColorG = fparg1;
    njCnkEasyLightColorB = fparg2;
}

void njCnkSetEasyLightIntensity(f32 fparg0, f32 fparg1) {
    njCnkEasyLightIntensity = fparg0;
    njCnkEasyLightAmbientIntensity = fparg1;
}

void njCnkSetEasyMultiAmbient(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkEasyMultiAmbientR = fparg0;
    njCnkEasyMultiAmbientG = fparg1;
    njCnkEasyMultiAmbientB = fparg2;
}
