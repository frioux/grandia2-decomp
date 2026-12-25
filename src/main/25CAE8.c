#include "common.h"

extern s32 D_002E7194;
extern s32 D_002E719C;
extern f32 D_002E71A0;
extern s32 D_002E71A4;

void func_0025CAE8(s32 value) {
    D_002E7194 = value;
}

void func_0025CAF8(s32 arg0, f32 fparg0) {
    D_002E719C = arg0;
    D_002E71A0 = fparg0;
    D_002E71A4 = 0;
}

void func_0025CB18(s32 arg0, f32 fparg0) {
    D_002E719C = arg0;
    D_002E71A0 = fparg0;
    D_002E71A4 = 0;
}

void func_0025CB38(void) {
    D_002E71A4 += 1;
}
