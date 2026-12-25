#include "common.h"

extern s32 D_002E8478;
extern char D_003FC8E0[];
extern void func_002A6A80(char *);
extern char D_003FC8F0[];
extern char D_003FC908[];
extern char D_003FC920[];
extern char D_003FC930[];
extern char D_003FC948[];
extern char D_003FC960[];
extern char D_003FC978[];

void func_0025A350(s32 value) {
    D_002E8478 = value;
}

void njMirror(void) {
    func_002A6A80(D_003FC8E0);
}

void njMotionRotateXYZ(void) {
    func_002A6A80(D_003FC8F0);
}

void njMotionRotateZXY(void) {
    func_002A6A80(D_003FC908);
}

void njMotionScale(void) {
    func_002A6A80(D_003FC920);
}

void njMotionTransform(void) {
    func_002A6A80(D_003FC930);
}

void njMotionTransformZXY(void) {
    func_002A6A80(D_003FC948);
}

void njMotionTranslate(void) {
    func_002A6A80(D_003FC960);
}

void njMultiLightMatrix(void) {
    func_002A6A80(D_003FC978);
}
