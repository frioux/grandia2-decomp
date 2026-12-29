#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod18CSpawn(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    v8 = ((M(s32, a0, 0x118)) + 0x194);
    vC = 0;
    while (vC < 128) {
        if (*(s32 *)v8 <= 0) break;
        vC = (vC + 1);
        v8 = (v8 + 44);
    }
    if (vC >= 128) return;
    vC = UnitPartPosition(4, 97);
    M(f32, v8, 0x14) = *(f32 *)vC;
    M(f32, v8, 0x18) = M(f32, vC, 0x4);
    M(f32, v8, 0x1c) = M(f32, vC, 0x8);
    M(f32, v8, 0x8) = 1.0f;
    M(f32, v8, 0x4) = 1.0f;
    M(s32, v8, 0x10) = 0;
    M(s32, v8, 0xc) = ((s32)((((f32)(syRand())) / 32768.0f) * 31.0f));
    if (!a1) {
        *(s32 *)v8 = 1;
        M(f32, v8, 0x24) = -8.0f;
        M(f32, v8, 0x20) = (njSin(M(s32, a0, 0xa8)) * 5.0f);
        M(f32, v8, 0x28) = (njCos(M(s32, a0, 0xa8)) * 5.0f);
        vC = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        v10 = ((((f32)(syRand())) / 32768.0f) * 8.0f);
        M(f32, v8, 0x20) = (M(f32, v8, 0x20) + (njSin(vC) * v10));
        M(f32, v8, 0x28) = (M(f32, v8, 0x28) + (njCos(vC) * v10));
    } else {
        *(s32 *)v8 = 3;
        M(f32, v8, 0x24) = (2.0f - ((((f32)(syRand())) / 32768.0f) * 4.0f));
        M(s32, v8, 0x20) = 0;
        M(s32, v8, 0x28) = 0;
        vC = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        v10 = ((((f32)(syRand())) / 32768.0f) * 6.0f);
        M(f32, v8, 0x20) = (M(f32, v8, 0x20) + (njSin(vC) * v10));
        M(f32, v8, 0x28) = (M(f32, v8, 0x28) + (njCos(vC) * v10));
    }
    M(f32, v8, 0x18) = (M(f32, v8, 0x18) + (M(f32, v8, 0x24) * 2.0f));
    M(f32, v8, 0x14) = (M(f32, v8, 0x14) + (M(f32, v8, 0x20) * 6.0f));
    M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) + (M(f32, v8, 0x28) * 6.0f));
}
