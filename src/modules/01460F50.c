#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_00108140[];
extern u8 D_0010823C[];

void func_01460F50(s32 a0, s32 a1) {
    switch (M(s32, a1, 0x1c)) {
    case 0:
        (*(s32 (**)(s32, s32))D_00108140)(0x57d, 0);
        (*(s32 (**)(s32, s32))D_00108140)(0x57e, 0);
        break;
    case 242:
    case 150:
    case 126:
    case 184:
    case 208:
        M(s32, a1, 0x20) = ((M(s32, a1, 0x20)) + 2);
        M(f32, a1, 0x24) = 1.0f;
        break;
    case 0x10e:
        (*(s32 (**)(s32, s32))D_00108140)(0x580, 0);
        (*(s32 (**)(s32, s32))D_00108140)(0x581, 0);
        break;
    case 0x14a:
        (*(s32 (**)(s32, s32))D_00108140)(0x582, 0);
        break;
    case 0x1da:
        (*(s32 (**)(s32, s32))D_00108140)(0x584, 0);
        break;
    case 0x230:
        (*(s32 (**)(s32, s32))D_00108140)(0x583, 0);
        break;
    case 0x4d0:
        (*(s32 (**)(s32, s32))D_00108140)(0x586, 0);
        break;
    }
    switch (M(s32, a1, 0x1c)) {
    case 0x3da:
    case 0x39c:
    case 0x386:
    case 0x3b4:
    case 0x3c6:
        M(s32, a1, 0x28) = ((M(s32, a1, 0x28)) + 3);
        M(f32, a1, 0x2c) = 1.0f;
        break;
    case 0x422:
    case 0x45a:
    case 0x438:
    case 0x428:
    case 0x432:
    case 0x40c:
    case 0x3f4:
    case 0x402:
    case 0x472:
    case 0x462:
    case 0x46c:
    case 0x444:
    case 0x456:
    case 0x412:
    case 0x41e:
    case 0x47c:
    case 0x490:
        M(s32, a1, 0x28) = ((M(s32, a1, 0x28)) + 2);
        M(f32, a1, 0x2c) = 1.0f;
        break;
    }
    if (M(s32, a1, 0x20) > 0) {
        if (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) <= M(f32, a1, 0x24))) {
            (*(s32 (**)(s32, s32, s32, s32))D_0010823C)(0x57f, 8, ((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 255.0f)), 0);
            M(f32, a1, 0x24) = 0.029411765f;
            M(s32, a1, 0x20)--;
        }
    }
    if (M(s32, a1, 0x28) > 0) {
        if (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) <= M(f32, a1, 0x2c))) {
            (*(s32 (**)(s32, s32, s32, s32))D_0010823C)(0x585, 8, ((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 255.0f)), 0);
            M(f32, a1, 0x2c) = 0.055555556f;
            M(s32, a1, 0x28)--;
        }
    }
}
