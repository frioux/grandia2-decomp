#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A44[];
extern s32 func_01077440(s32);

void func_010772F0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 24);
    if (*(f32 *)v8 <= 0.0f) return;
    if (M(s32, v8, 0x14) < 33) {
        M(f32, v8, 0x4) = (((*(f32 (**)(s32))D_00100A44)(((M(s32, v8, 0x14)) * 0x200)) * 0.7f) + 0.3f);
        if (M(s32, v8, 0x14) < 8) {
            vC = 0;
            while (vC < 4) {
                func_01077440(a0);
                vC = (vC + 1);
            }
        }
    }
    M(s32, v8, 0x14)++;
    if (M(s32, v8, 0x14) >= 48) {
        *(s32 *)v8 = 0;
    }
}
