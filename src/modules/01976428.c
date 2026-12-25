#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108070[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern u8 D_019780F0[];

void func_01976428(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)D_019780F0;
    v14 = M(s32, v10, 0x118);
    if (a1 == 45) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 69) {
        (*(s32 (**)(s32, s32, f32, s32))D_00108070)((((M(s32, v10, 0x58)) * 0x254) + (*(s32 *)D_001082F8)), M(s32, (((M(s32, v10, 0x58)) * 0x254) + (*(s32 *)D_001082F8)), 0xa8), 0.0f, 0);
    } else if (a1 == 0x12c) {
        M(s32, v10, 0x54)++;
    }
    switch (a1) {
    case 2:
        (*(s32 (**)(s32, s32))D_00108140)(0xb1a, 0);
        break;
    case 41:
        (*(s32 (**)(s32, s32))D_00108140)(0xb1b, 0);
        break;
    case 81:
        (*(s32 (**)(s32, s32))D_00108140)(0xb1c, 0);
        break;
    case 121:
        (*(s32 (**)(s32, s32))D_00108140)(0xb1d, 0);
        break;
    case 161:
        (*(s32 (**)(s32, s32))D_00108140)(0xb1e, 0);
        break;
    case 201:
        (*(s32 (**)(s32, s32))D_00108140)(0xb1f, 0);
        break;
    case 241:
        (*(s32 (**)(s32, s32))D_00108140)(0xb20, 0);
        break;
    case 0x119:
        (*(s32 (**)(s32, s32))D_00108140)(0xb21, 0);
        break;
    }
}
