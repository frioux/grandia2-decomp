#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_001080F8[];
extern u8 D_001081B4[];
extern u8 D_001082F8[];
extern s32 func_015300A8(s32, s32);
extern s32 func_01530598(s32);
extern s32 func_01530698(s32, s32);
extern s32 func_01530E50(s32, s32);
extern s32 func_01531CB8();
extern s32 func_01532B40();
extern s32 func_01532C50();
extern s32 func_01532D60();

void func_01530930(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v4, 0x38) = 1;
        switch (M(s32, v4, 0xac)) {
        case 143:
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 96, v8, func_01532C50);
            break;
        default:
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 96, v8, func_01532D60);
            break;
        }
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_015300A8(a0, v4);
        if (!(M(s32, v4, 0x38))) {
            func_01530698(a0, v4);
            M(s32, a0, 0x24) = func_01531CB8;
            (*(s32 (**)(s32, s32))D_001080F8)(*(s32 *)v8, 5);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        func_01530E50(a0, v4);
        if (M(s32, a0, 0xc) < 33) {
            (*(s32 (**)(s32, s32, f32))D_001081B4)(0, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 1, 1.0f);
        }
        if (M(s32, a0, 0xc) == 128) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    case 3:
        M(f32, (((M(s32, v8, 0x58)) * 0x254) + (*(s32 *)D_001082F8)), 0x108) = M(f32, v4, 0x9c);
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 120, (((M(s32, v8, 0x58)) * 0x254) + (*(s32 *)D_001082F8)), func_01532B40);
        M(s32, v4, 0x3c) = 0;
        M(s32, v4, 0x38)++;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 4:
        if (M(s32, a0, 0xc) < 33) {
            vC = (((f32)(M(s32, a0, 0xc))) / 32.0f);
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 1, (1.0f - vC));
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 2, vC);
        }
        func_01530E50(a0, v4);
        break;
    case 5:
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 6:
        func_01530E50(a0, v4);
        if (M(s32, a0, 0xc) == 3) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 128, 0, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 7:
        if (M(s32, a0, 0xc) < 33) {
            (*(s32 (**)(s32, s32, f32))D_001081B4)(0, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            (*(s32 (**)(s32, s32, f32))D_001081B4)(v8, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) == 64) {
            M(s32, a0, 0x24) = 0;
            func_01530598(a0);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    }
}
