#include "common.h"

extern void njCnkStartMotion(s32);
extern void njCnkSetShapeMotion(s32, s32, f32);
extern void thCnkLightSet(s32);
extern void thCnkDrawMotionTree(s32, s32);
extern s32 njCnkShapeMotion;

void njCnkEasyMultiDrawShapeMotion(s32 a, s32 b, s32 c) {
    njCnkStartMotion(b);
    njCnkSetShapeMotion(c, 0, 0.0f);
    thCnkLightSet(0x20);
    thCnkDrawMotionTree(a, c);
    if (njCnkShapeMotion != 0) {
        njCnkShapeMotion = 0;
    }
}
