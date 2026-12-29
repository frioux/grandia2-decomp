#include "common.h"

extern char D_003FC0B0[];
extern void scePrintf(char *);
extern f32 njCnkSimpleLightX;
extern f32 njCnkSimpleLightY;
extern f32 njCnkSimpleLightZ;
extern f32 njCnkSimpleLightColorR;
extern f32 njCnkSimpleLightColorG;
extern f32 njCnkSimpleLightColorB;
extern f32 njCnkSimpleLightIntensity;
extern f32 njCnkSimpleLightAmbientIntensity;

void func_002578D0(void) {
}

void func_002578D8(void) {
}

void njCnkSetMotionCallback(void) {
    scePrintf(D_003FC0B0);
}

void njCnkSetSimpleLight(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkSimpleLightX = fparg0;
    njCnkSimpleLightY = fparg1;
    njCnkSimpleLightZ = fparg2;
}

void njCnkSetSimpleLightColor(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkSimpleLightColorR = fparg0;
    njCnkSimpleLightColorG = fparg1;
    njCnkSimpleLightColorB = fparg2;
}

void njCnkSetSimpleLightIntensity(f32 fparg0, f32 fparg1) {
    njCnkSimpleLightIntensity = fparg0;
    njCnkSimpleLightAmbientIntensity = fparg1;
}

extern f32 njCnkSimpleMultiAmbientR, njCnkSimpleMultiAmbientG, njCnkSimpleMultiAmbientB;

void njCnkSetSimpleMultiAmbient(f32 a, f32 unused, f32 b) {
    njCnkSimpleMultiAmbientR = a;
    njCnkSimpleMultiAmbientG = b;
    njCnkSimpleMultiAmbientB = b;
}
