/* Ninja chunk models: the calls that draw a model or an object tree. */
#include "common.h"

extern char D_003FBE38[];
extern void scePrintf(char *);
extern char D_003FBE50[];
extern char D_003FBE70[];
extern char D_003FBE80[];
extern char D_003FBE90[];
extern char D_003FBEA0[];
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(s32, s32);
extern char D_003FBEB0[];
extern char D_003FBEC8[];
extern char D_003FBEE0[];
extern char D_003FBEF8[];
extern char D_003FBF10[];
extern void njCnkStartMotion(s32, f32);
extern void thCnkDrawMotionTree(s32, s32);
extern char D_003FBF30[];
extern void njCnkSetShapeMotion(s32, s32, f32);
extern s32 njCnkShapeMotion;
extern char D_003FBF50[];
extern char D_003FBF70[];
extern void thCnkDrawObjectTree(s32);
extern char D_003FBF90[];
extern s32 cnkMorphVertices;
extern char D_003FBFB8[];

void njCardinalSpline(void) {
    scePrintf(D_003FBE38);
}

void njChangeSystem(void) {
}

void njChangeTextureMemorySize(void) {
    scePrintf(D_003FBE50);
}

void njClearMatrix(void) {
    scePrintf(D_003FBE70);
}

void njClip2D(void) {
    scePrintf(D_003FBE80);
}

void njClipZ(void) {
    scePrintf(D_003FBE90);
}

void njCloseBinary(void) {
    scePrintf(D_003FBEA0);
}

void njCnkDrawModel(s32 arg0) {
    thCnkLightSet(0x1A);
    thCnkDrawModel(arg0, 0);
}

void njCnkDrawMotion(void) {
    scePrintf(D_003FBEB0);
}

void njCnkDrawMotionLink(void) {
    scePrintf(D_003FBEC8);
}

void njCnkDrawObject(void) {
    scePrintf(D_003FBEE0);
}

void njCnkDrawShapeMotion(void) {
    scePrintf(D_003FBEF8);
}

void njCnkDrawShapeMotionLink(void) {
    scePrintf(D_003FBF10);
}

void njCnkEasyDrawModel(s32 arg0) {
    thCnkLightSet(0x16);
    thCnkDrawModel(arg0, 0);
}

void njCnkEasyDrawMotion(s32 arg0, s32 arg1) {
    ((void (*)(s32))njCnkStartMotion)(arg1);
    thCnkLightSet(0x16);
    thCnkDrawMotionTree(arg0, 0);
}

void njCnkEasyDrawMotionLink(void) {
    scePrintf(D_003FBF30);
}

void njCnkEasyDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(22);
    thCnkDrawMotionTree(a, 0);
}

void njCnkEasyDrawShapeMotion(s32 a, s32 b, s32 c) {
    ((void (*)(s32))njCnkStartMotion)(b);
    njCnkSetShapeMotion(c, 0, 0.0f);
    thCnkLightSet(0x16);
    thCnkDrawMotionTree(a, c);
    if (njCnkShapeMotion != 0) {
        njCnkShapeMotion = 0;
    }
}

void njCnkEasyDrawShapeMotionLink(void) {
    scePrintf(D_003FBF50);
}

void njCnkEasyMultiDrawModel(s32 arg0) {
    thCnkLightSet(0x20);
    thCnkDrawModel(arg0, 0);
}

void njCnkEasyMultiDrawMotion(s32 arg0, s32 arg1) {
    ((void (*)(s32))njCnkStartMotion)(arg1);
    thCnkLightSet(0x20);
    thCnkDrawMotionTree(arg0, 0);
}

void njCnkEasyMultiDrawMotionLink(void) {
    scePrintf(D_003FBF70);
}

void njCnkEasyMultiDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(32);
    thCnkDrawObjectTree(a);
}

void njCnkEasyMultiDrawShapeMotion(s32 a, s32 b, s32 c) {
    ((void (*)(s32))njCnkStartMotion)(b);
    njCnkSetShapeMotion(c, 0, 0.0f);
    thCnkLightSet(0x20);
    thCnkDrawMotionTree(a, c);
    if (njCnkShapeMotion != 0) {
        njCnkShapeMotion = 0;
    }
}

void njCnkEasyMultiDrawShapeMotionLink(void) {
    scePrintf(D_003FBF90);
}

s32 func_00257398(s32 unused, s32 value) {
    if (value != 0) {
        cnkMorphVertices = value;
    }
    return 0;
}

void njCnkModDrawModel(void) {
    scePrintf(D_003FBFB8);
}

void njCnkModDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(18);
    thCnkDrawObjectTree(a);
}
