#include "common.h"

extern char D_003FD1F8[];
extern void scePrintf(char *);
extern s32 D_002E750C;
extern void _cleanup(s32);
extern void func_00268540(s32, s32);
extern void func_0025CAF8(s32, f32);
extern void func_00268700(s32, s32);

void njYawCameraInterest(void) {
    scePrintf(D_003FD1F8);
}

void func_0025DBF0(s32 value) {
    D_002E750C = value;
}

void njCnkGaMultiDrawModel(s32 arg0) {
    _cleanup(0x18);
    func_00268540(arg0, 0);
}

void njCnkGaMultiDrawObject(s32 a) {
    func_0025CAF8(0, 0.0f);
    _cleanup(24);
    func_00268700(a, 0);
}
