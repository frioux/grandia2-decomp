#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001015C0[];
extern u8 D_00108140[];
extern u8 D_01029900[];

void func_010267F0(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    v10 = *(s32 *)D_01029900;
    v14 = M(s32, v10, 0x118);
    v18 = M(s32, v10, 0x120);
    if (a1 == 75) {
        (*(s32 (**)(s32, s32))D_001015C0)(a0, 1);
    } else if (a1 == 195) {
        M(s32, v10, 0x54)++;
    }
    switch (a1) {
    case 17:
        (*(s32 (**)(s32, s32))D_00108140)(0x216, 0);
        break;
    case 55:
        (*(s32 (**)(s32, s32))D_00108140)(0x8b9, 0);
        break;
    case 75:
        (*(s32 (**)(s32, s32))D_00108140)(0x8ba, 0);
        break;
    case 135:
        (*(s32 (**)(s32, s32))D_00108140)(0x8bb, 0);
        break;
    case 165:
        (*(s32 (**)(s32, s32))D_00108140)(0x8bc, 0);
        break;
    case 205:
        (*(s32 (**)(s32, s32))D_00108140)(0x8bd, 0);
        break;
    }
}
