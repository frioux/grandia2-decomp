#include "common.h"

extern void func_0025CAF8(s32);
extern void func_002574E8(s32, s32, f32);
extern void _cleanup(s32);
extern void func_00268700(s32, s32);
extern s32 D_002E71A8;

void njCnkEasyMultiDrawShapeMotion(s32 a, s32 b, s32 c) {
    func_0025CAF8(b);
    func_002574E8(c, 0, 0.0f);
    _cleanup(0x20);
    func_00268700(a, c);
    if (D_002E71A8 != 0) {
        D_002E71A8 = 0;
    }
}
