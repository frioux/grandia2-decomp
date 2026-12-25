#include "common.h"

extern char D_003FC0B0[];
extern void func_002A6A80(char *);
extern f32 D_002E71F0;
extern f32 D_002E71F4;
extern f32 D_002E71F8;
extern f32 D_002E71E4;
extern f32 D_002E71E8;
extern f32 D_002E71EC;
extern f32 D_002E71FC;
extern f32 D_002E7200;

void func_002578D0(void) {
}

void func_002578D8(void) {
}

void njCnkSetMotionCallback(void) {
    func_002A6A80(D_003FC0B0);
}

void func_002578F0(f32 fparg0, f32 fparg1, f32 fparg2) {
    D_002E71F0 = fparg0;
    D_002E71F4 = fparg1;
    D_002E71F8 = fparg2;
}

void func_00257910(f32 fparg0, f32 fparg1, f32 fparg2) {
    D_002E71E4 = fparg0;
    D_002E71E8 = fparg1;
    D_002E71EC = fparg2;
}

void func_00257930(f32 fparg0, f32 fparg1) {
    D_002E71FC = fparg0;
    D_002E7200 = fparg1;
}

extern f32 D_002E7208, D_002E720C, D_002E7210;

void func_00257948(f32 a, f32 unused, f32 b) {
    D_002E7208 = a;
    D_002E720C = b;
    D_002E7210 = b;
}
