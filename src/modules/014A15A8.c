#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108140[];
extern u8 D_0010823C[];
extern u8 D_014A3D30[];

void func_014A15A8(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)D_014A3D30;
    v14 = M(s32, v10, 0x14);
    if (a1 == 81) {
        M(s32, v14, 0x44)++;
    } else if (a1 == 156) {
        M(s32, v14, 0x44)++;
    }
    switch (a1) {
    case 16:
        (*(s32 (**)(s32, s32, s32, s32))D_0010823C)(0x59c, 8, 64, 0);
        break;
    case 20:
        (*(s32 (**)(s32, s32))D_00108140)(0x59e, 0);
        break;
    case 62:
        (*(s32 (**)(s32, s32, s32, s32))D_0010823C)(0x59d, 8, 192, 0);
        break;
    case 65:
        (*(s32 (**)(s32, s32))D_00108140)(0x59f, 0);
        break;
    case 90:
        (*(s32 (**)(s32, s32))D_00108140)(0x5a2, 0);
        break;
    case 124:
        (*(s32 (**)(s32, s32))D_00108140)(0x5a0, 0);
        break;
    case 152:
        (*(s32 (**)(s32, s32))D_00108140)(0x5a1, 0);
        break;
    case 0x100:
        (*(s32 (**)(s32, s32))D_00108140)(0x5a3, 0);
        break;
    }
}
