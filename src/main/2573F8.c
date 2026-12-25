#include "common.h"

extern char D_003FBFD0[];
extern void func_002A6A80(char *);
extern char D_003FBFE8[];
extern char D_003FC000[];
extern char D_003FC018[];
extern char D_003FC030[];

s32 func_002573F8(void) {
    return 0;
}

void njCnkMotionQuaternion(void) {
    func_002A6A80(D_003FBFD0);
}

void njCnkMotionRotateXYZ(void) {
    func_002A6A80(D_003FBFE8);
}

void njCnkMotionRotateZXY(void) {
    func_002A6A80(D_003FC000);
}

void njCnkMotionScale(void) {
    func_002A6A80(D_003FC018);
}

void njCnkMotionTransform(void) {
    func_002A6A80(D_003FC030);
}
