#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_013D4DA0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    f32 v18;
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    vC = (a1 + 0x4ec);
    v10 = (a1 + 0x5cc);
    while ((u32)vC < v10) {
        v14 = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
        v18 = (((((f32)syRand()) / 32768.0f) * M(f32, a1, 0x68)) * 0.75f);
        *(f32 *)vC = (M(f32, v8, 0x80) + (njCos(v14) * v18));
        M(f32, vC, 0x4) = (((((f32)syRand()) / 32768.0f) * 48.0f) + 16.0f);
        M(f32, vC, 0x8) = (M(f32, v8, 0x88) + (njSin(v14) * v18));
        M(s32, vC, 0xc) = ((s32)(((((f32)syRand()) / 32768.0f) * 1.2e+02f) - 32.0f));
        M(s32, vC, 0x10) = ((s32)((((f32)syRand()) / 32768.0f) * 3.0f));
        M(s32, vC, 0x14) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
        M(s32, vC, 0x18) = ((((u32)((((f32)syRand()) / 32768.0f) * 4.0f)) * 4) | 51);
        vC = (vC + 28);
    }
}
