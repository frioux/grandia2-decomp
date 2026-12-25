#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_019501F8();
extern s32 func_01950380();
extern s32 func_019507B0();
extern s32 func_01950D80();
extern s32 func_01951CC8(s32);

void func_019500C0(s32 a0, s32 a1) {
    if (((a1 >= 64) && (a1 < 128))) {
        if (a1 != 126) {
            func_01951CC8(a0);
        }
        M(s32, a0, 0xe8) = func_019501F8;
    } else {
        switch (a1) {
        case 2:
            func_01951CC8(a0);
            M(s32, a0, 0xe8) = func_01950D80;
            break;
        case 128:
            M(s32, a0, 0xe8) = func_01950380;
            break;
        case 164:
            M(s32, a0, 0xe8) = func_019507B0;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
        }
    }
}
