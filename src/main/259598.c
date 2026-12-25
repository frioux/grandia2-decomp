#include "common.h"

extern s32 D_002E71B4;
extern void func_0025FF98();
extern void func_00269700();
extern s32 D_002E6C0C;
extern s32 D_0040B844;

void func_00259598(void) {
}

void func_002595A0(s32 value) {
    D_002E71B4 = value;
}

void func_002595B0(void) {
    D_002E6C0C = 0;
    func_00269700();
    D_0040B844 = 0;
    func_0025FF98();
}
