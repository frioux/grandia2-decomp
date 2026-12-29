/* Ninja chunk models: the simple drawing path. */
#include "ninja.h"

extern void scePrintf(const char *format, ...);
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(void *model, s32 flags);
extern void njCnkStartMotion(void *motion, f32 frame);
extern void thCnkDrawMotionTree(NJS_OBJECT *object, void *shape);
extern void thCnkDrawObjectTree(NJS_OBJECT *object);
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;

void func_00257B88(void) {
}

void njCnkSetUvScroll(void) {
    scePrintf(STR_003FC0C8);
}

void njCnkSimpleDrawModel(void *model) {
    thCnkLightSet(0x1E);
    thCnkDrawModel(model, 0);
}

void njCnkSimpleDrawMotion(void) {
    scePrintf(STR_003FC0E0);
}

void njCnkSimpleDrawMotionLink(void) {
    scePrintf(STR_003FC0F8);
}

void njCnkSimpleDrawObject(NJS_OBJECT *object) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(30);
    thCnkDrawMotionTree(object, 0);
}

void njCnkSimpleDrawShapeMotion(void) {
    scePrintf(STR_003FC118);
}

void njCnkSimpleDrawShapeMotionLink(void) {
    scePrintf(STR_003FC138);
}

void njCnkSimpleMultiDrawModel(void *model) {
    thCnkLightSet(0x22);
    thCnkDrawModel(model, 0);
}

void njCnkSimpleMultiDrawMotion(void) {
    scePrintf(STR_003FC158);
}

void njCnkSimpleMultiDrawMotionLink(void) {
    scePrintf(STR_003FC178);
}

void njCnkSimpleMultiDrawObject(NJS_OBJECT *object) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(34);
    thCnkDrawObjectTree(object);
}

void njCnkSimpleMultiDrawShapeMotion(void) {
    scePrintf(STR_003FC198);
}

void njCnkSimpleMultiDrawShapeMotionLink(void) {
    scePrintf(STR_003FC1C0);
}

void njCollisionCheckBB(void) {
    scePrintf(STR_003FC1E8);
}

void njCollisionCheckBC(void) {
    scePrintf(STR_003FC200);
}

void njCollisionCheckBS(void) {
    scePrintf(STR_003FC218);
}

void njCollisionCheckCC(void) {
    scePrintf(STR_003FC230);
}

void njCollisionCheckSC(void) {
    scePrintf(STR_003FC248);
}

void njCollisionCheckSS(void) {
    scePrintf(STR_003FC260);
}

/* 0 is the source's factor, anything else the destination's */
void njColorBlendingMode(s32 target, s32 mode) {
    if (target == 0) {
        njBlendSrcMode = mode;
        return;
    }
    njBlendDstMode = mode;
}
