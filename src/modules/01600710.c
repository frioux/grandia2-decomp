#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern s32 func_01600068(s32, s32);
extern s32 func_016004A8(s32);
extern s32 func_01600550(s32, s32);
extern s32 func_01600A18(s32, s32);
extern s32 func_01601750();
extern s32 func_01602B40();

void func_01600710(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v4, 0x150) = 1;
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 96, (((M(s32, v8, 0x58)) * 0x254) + (*(s32 *)D_001082F8)), func_01602B40);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_01600068(a0, v4);
        if (!M(s32, v4, 0x150)) {
            func_01600550(a0, v4);
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
    case 3:
        if (((M(s32, a0, 0x8) == 3) && (M(s32, a0, 0xc) >= 31))) {
            M(s32, v4, 0x154) = 0;
            M(s32, v4, 0x150)++;
            M(s32, a0, 0x24) = func_01601750;
            (*(s32 (**)(s32, s32))D_00108140)(0x636, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        func_01600A18(a0, v4);
        break;
    case 5:
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 6:
        if (M(s32, a0, 0xc) == 3) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 128, 0, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 7:
        if (M(s32, a0, 0xc) == 64) {
            M(s32, a0, 0x24) = 0;
            func_016004A8(a0);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    }
}
