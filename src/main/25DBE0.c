#include "common.h"

extern char D_003FD1F8[];
extern void func_002A6A80(char *);
extern s32 D_002E750C;
extern void func_00266490(s32);
extern void func_00268540(s32, s32);

void njYawCameraInterest(void) {
    func_002A6A80(D_003FD1F8);
}

void func_0025DBF0(s32 value) {
    D_002E750C = value;
}

void func_0025DC00(s32 arg0) {
    func_00266490(0x18);
    func_00268540(arg0, 0);
}
