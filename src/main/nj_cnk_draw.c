/* Ninja chunk models: the calls that draw a model or an object tree. */
#include "ninja.h"

extern void scePrintf(const char *format, ...);
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(void *model, s32 flags);
extern void njCnkStartMotion(void *motion, f32 frame);
extern void thCnkDrawMotionTree(NJS_OBJECT *object, void *shape);
extern void njCnkSetShapeMotion(void *motion, void *arg, f32 frame);
extern void *njCnkShapeMotion;
extern void thCnkDrawObjectTree(NJS_OBJECT *object);
extern void *cnkMorphVertices;

void njCardinalSpline(void) {
    scePrintf(STR_003FBE38);
}

void njChangeSystem(void) {
}

void njChangeTextureMemorySize(void) {
    scePrintf(STR_003FBE50);
}

void njClearMatrix(void) {
    scePrintf(STR_003FBE70);
}

void njClip2D(void) {
    scePrintf(STR_003FBE80);
}

void njClipZ(void) {
    scePrintf(STR_003FBE90);
}

void njCloseBinary(void) {
    scePrintf(STR_003FBEA0);
}

void njCnkDrawModel(void *model) {
    thCnkLightSet(0x1A);
    thCnkDrawModel(model, 0);
}

void njCnkDrawMotion(void) {
    scePrintf(STR_003FBEB0);
}

void njCnkDrawMotionLink(void) {
    scePrintf(STR_003FBEC8);
}

void njCnkDrawObject(void) {
    scePrintf(STR_003FBEE0);
}

void njCnkDrawShapeMotion(void) {
    scePrintf(STR_003FBEF8);
}

void njCnkDrawShapeMotionLink(void) {
    scePrintf(STR_003FBF10);
}

void njCnkEasyDrawModel(void *model) {
    thCnkLightSet(0x16);
    thCnkDrawModel(model, 0);
}

void njCnkEasyDrawMotion(NJS_OBJECT *object, void *motion, f32 frame) {
    njCnkStartMotion(motion, frame);
    thCnkLightSet(0x16);
    thCnkDrawMotionTree(object, 0);
}

void njCnkEasyDrawMotionLink(void) {
    scePrintf(STR_003FBF30);
}

void njCnkEasyDrawObject(NJS_OBJECT *object) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(22);
    thCnkDrawMotionTree(object, 0);
}

void njCnkEasyDrawShapeMotion(NJS_OBJECT *object, void *motion, void *shape, f32 frame) {
    njCnkStartMotion(motion, frame);
    njCnkSetShapeMotion(shape, 0, 0.0f);
    thCnkLightSet(0x16);
    thCnkDrawMotionTree(object, shape);
    if (njCnkShapeMotion != 0) {
        njCnkShapeMotion = 0;
    }
}

void njCnkEasyDrawShapeMotionLink(void) {
    scePrintf(STR_003FBF50);
}

void njCnkEasyMultiDrawModel(void *model) {
    thCnkLightSet(0x20);
    thCnkDrawModel(model, 0);
}

void njCnkEasyMultiDrawMotion(NJS_OBJECT *object, void *motion, f32 frame) {
    njCnkStartMotion(motion, frame);
    thCnkLightSet(0x20);
    thCnkDrawMotionTree(object, 0);
}

void njCnkEasyMultiDrawMotionLink(void) {
    scePrintf(STR_003FBF70);
}

void njCnkEasyMultiDrawObject(NJS_OBJECT *object) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(32);
    thCnkDrawObjectTree(object);
}

void njCnkEasyMultiDrawShapeMotion(NJS_OBJECT *object, void *motion, void *shape, f32 frame) {
    njCnkStartMotion(motion, frame);
    njCnkSetShapeMotion(shape, 0, 0.0f);
    thCnkLightSet(0x20);
    thCnkDrawMotionTree(object, shape);
    if (njCnkShapeMotion != 0) {
        njCnkShapeMotion = 0;
    }
}

void njCnkEasyMultiDrawShapeMotionLink(void) {
    scePrintf(STR_003FBF90);
}

/* the vertices a shape motion writes to */
s32 func_00257398(void *object, void *vertices) {
    if (vertices != 0) {
        cnkMorphVertices = vertices;
    }
    return 0;
}

void njCnkModDrawModel(void) {
    scePrintf(STR_003FBFB8);
}

void njCnkModDrawObject(NJS_OBJECT *object) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(18);
    thCnkDrawObjectTree(object);
}
