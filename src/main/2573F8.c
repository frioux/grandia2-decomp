#include "common.h"

extern char D_003FBFD0[];
extern void scePrintf(char *);
extern char D_003FBFE8[];
extern char D_003FC000[];
extern char D_003FC018[];
extern char D_003FC030[];
extern void thMotionNodeMatrix(s32);
extern s32 njCurrentMatrix;
extern s32 njCnkMotionNode;

s32 func_002573F8(void) {
    return 0;
}

void njCnkMotionQuaternion(void) {
    scePrintf(D_003FBFD0);
}

void njCnkMotionRotateXYZ(void) {
    scePrintf(D_003FBFE8);
}

void njCnkMotionRotateZXY(void) {
    scePrintf(D_003FC000);
}

void njCnkMotionScale(void) {
    scePrintf(D_003FC018);
}

void njCnkMotionTransform(void) {
    scePrintf(D_003FC030);
}

void njCnkMotionTransformXYZ(s32 arg0) {
    s32 var_a0;

    var_a0 = arg0;
    if (var_a0 == 0) {
        var_a0 = njCurrentMatrix;
    }
    thMotionNodeMatrix(var_a0);
    njCnkMotionNode += 1;
}
