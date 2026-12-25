#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108190[];
extern s32 func_01241460(s32, s32, s32, s32);
extern s32 func_01241798(s32, s32, s32, s32);

void func_01241258(s32 a0, s32 a1) {
    M(s32, a1, 0x170)++;
    switch (M(s32, a1, 0x16c)) {
    case 0:
        if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
            M(s32, a1, 0x2230) = 0;
            M(s32, a1, 0x4280) = 0;
            M(s32, a1, 0x170) = 0;
            M(s32, a1, 0x16c)++;
        }
        func_01241798(a0, a1, (a1 + 0x1e4), 2);
        break;
    case 1:
        if (M(s32, a1, 0x170) == 64) {
            M(s32, a1, 0x1e4)++;
            M(s32, a1, 0x2234)++;
            M(s32, a1, 0x170) = 0;
            M(s32, a1, 0x16c)++;
        }
        func_01241798(a0, a1, (a1 + 0x1e4), 2);
        break;
    case 2:
        if (!(func_01241798(a0, a1, (a1 + 0x1e4), 2))) {
            M(s32, a0, 0x54)++;
        }
        break;
    }
    func_01241460(a0, (a1 + 0x1e4), (a1 + 0x17c), 12);
}
