#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108050[];
extern u8 D_001082F8[];

void func_018708A8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x11c);
    vC = *(s32 *)v4;
    if (!vC) {
        v8 = ((*(s32 *)D_001082F8) + 0x950);
        vC = 4;
        while (vC < 8) {
            if (((M(s32, v8, 0x48) >= 64) && (M(s32, v8, 0xc0) == 2) && (M(f32, v8, 0xc8) <= 0.0f))) {
                break;
            }
            vC = (vC + 1);
            v8 = (v8 + 0x254);
        }
    } else {
        v8 = ((*(s32 *)D_001082F8) + (vC * 0x254));
    }
    if (vC < 8) {
        if (((M(s32, a0, 0x48) != 128) && (M(s32, a0, 0x48) != 164))) {
        } else {
            M(s32, v4, 0x4) = M(s32, a0, 0x48);
            M(s32, v4, 0x8) = M(s32, a0, 0x50);
            *(s32 *)v4 = vC;
            (*(s32 (**)(s32, s32))D_00108050)(a0, 165);
        }
        M(s32, ((*(s32 *)D_001082F8) + 0x950), 0xd8) = 1;
        M(s32, ((*(s32 *)D_001082F8) + 0xba4), 0xd8) = 1;
        M(s32, ((*(s32 *)D_001082F8) + 0xdf8), 0xd8) = 1;
        M(s32, ((*(s32 *)D_001082F8) + 0x104c), 0xd8) = 1;
    }
}
