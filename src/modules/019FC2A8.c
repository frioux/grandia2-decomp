#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A44[];
extern u8 D_00108114[];

void func_019FC2A8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 0x380);
    if (*(f32 *)v8 <= 0.0f) return;
    if (M(s32, v8, 0x4) < 9) {
        *(f32 *)v8 = (((f32)(M(s32, v8, 0x4))) / 8.0f);
        M(f32, v8, 0x8) = (*(f32 (**)(s32))D_00100A44)(((M(s32, v8, 0x4)) * 0x800));
    } else if (M(s32, v8, 0x4) >= 61) {
        *(f32 *)v8 = (*(f32 *)v8 - 0.05f);
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) - 0.025f);
    }
    vC = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 54);
    M(f32, v8, 0xc) = *(f32 *)vC;
    M(f32, v8, 0x10) = M(f32, vC, 0x8);
    M(s32, v8, 0x4)++;
}
