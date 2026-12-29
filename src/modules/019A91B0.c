#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod19ASpawn(s32, s32, f32, f32, f32);

void func_019A91B0(s32 a0, f32 a1, f32 a2) {
    s32 vC;
    s32 v10;
    vC = ((M(s32, a0, 0x118)) + 0x13b8);
    v10 = 0;
    while (v10 < 128) {
        if (*(f32 *)vC <= 0.0f) {
            break;
        }
        v10 = (v10 + 1);
        vC = (vC + 16);
    }
    if (v10 >= 128) {
    } else {
        *(f32 *)vC = 1.0f;
        M(f32, vC, 0x8) = a1;
        M(f32, vC, 0xc) = a2;
        M(f32, vC, 0x4) = 1.0f;
        v10 = 0;
        while (v10 < 4) {
            FxMod19ASpawn(a0, 0, a1, 0.0f, a2);
            v10 = (v10 + 1);
        }
    }
}
