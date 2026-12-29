/* Ninja chunk models: the simple drawing path. */
#include "common.h"

extern char D_003FC0C8[];
extern void scePrintf(char *);
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(s32, s32);
extern char D_003FC0E0[];
extern char D_003FC0F8[];
extern void njCnkStartMotion(s32, f32);
extern void thCnkDrawMotionTree(s32, s32);
extern char D_003FC118[];
extern char D_003FC138[];
extern char D_003FC158[];
extern char D_003FC178[];
extern void thCnkDrawObjectTree(s32);
extern char D_003FC198[];
extern char D_003FC1C0[];
extern char D_003FC1E8[];
extern char D_003FC200[];
extern char D_003FC218[];
extern char D_003FC230[];
extern char D_003FC248[];
extern char D_003FC260[];
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;

void func_00257B88(void) {
}

void njCnkSetUvScroll(void) {
    scePrintf(D_003FC0C8);
}

void njCnkSimpleDrawModel(s32 arg0) {
    thCnkLightSet(0x1E);
    thCnkDrawModel(arg0, 0);
}

void njCnkSimpleDrawMotion(void) {
    scePrintf(D_003FC0E0);
}

void njCnkSimpleDrawMotionLink(void) {
    scePrintf(D_003FC0F8);
}

void njCnkSimpleDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(30);
    thCnkDrawMotionTree(a, 0);
}

void njCnkSimpleDrawShapeMotion(void) {
    scePrintf(D_003FC118);
}

void njCnkSimpleDrawShapeMotionLink(void) {
    scePrintf(D_003FC138);
}

void njCnkSimpleMultiDrawModel(s32 arg0) {
    thCnkLightSet(0x22);
    thCnkDrawModel(arg0, 0);
}

void njCnkSimpleMultiDrawMotion(void) {
    scePrintf(D_003FC158);
}

void njCnkSimpleMultiDrawMotionLink(void) {
    scePrintf(D_003FC178);
}

void njCnkSimpleMultiDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(34);
    thCnkDrawObjectTree(a);
}

void njCnkSimpleMultiDrawShapeMotion(void) {
    scePrintf(D_003FC198);
}

void njCnkSimpleMultiDrawShapeMotionLink(void) {
    scePrintf(D_003FC1C0);
}

void njCollisionCheckBB(void) {
    scePrintf(D_003FC1E8);
}

void njCollisionCheckBC(void) {
    scePrintf(D_003FC200);
}

void njCollisionCheckBS(void) {
    scePrintf(D_003FC218);
}

void njCollisionCheckCC(void) {
    scePrintf(D_003FC230);
}

void njCollisionCheckSC(void) {
    scePrintf(D_003FC248);
}

void njCollisionCheckSS(void) {
    scePrintf(D_003FC260);
}

void njColorBlendingMode(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        njBlendSrcMode = arg1;
        return;
    }
    njBlendDstMode = arg1;
}
