#include "common.h"

extern char D_003FBFD0[];
extern void func_002A6A80(char *);
extern char D_003FBFE8[];
extern char D_003FC000[];
extern char D_003FC018[];
extern char D_003FC030[];
extern void func_00268D38(s32);
extern s32 D_002E6BA0;
extern s32 D_002E71A4;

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

void func_00257450(s32 arg0) {
    s32 var_a0;

    var_a0 = arg0;
    if (var_a0 == 0) {
        var_a0 = D_002E6BA0;
    }
    func_00268D38(var_a0);
    D_002E71A4 += 1;
}
