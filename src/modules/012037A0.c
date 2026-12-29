#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_012037A0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    f32 v18;
    s32 v1C;
    v4 = ((*(s32 *)btlUnitsPtr) + ((M(s32, a0, 0x58)) * 0x254));
    v8 = M(s32, a0, 0x118);
    vC = (v8 + 72);
    M(s32, v8, 0x44) = 0;
    v10 = 0;
    v18 = 1.0f;
    while (v10 < 64) {
        v14 = ((njCos((v10 * 0x100)) + v18) * 0.5f);
        v1C = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        *(f32 *)vC = (((M(f32, v8, 0x40) * v14) * njSin(v1C)) + M(f32, v4, 0x80));
        M(f32, vC, 0x4) = (v14 * -1e+02f);
        M(f32, vC, 0x8) = (((M(f32, v8, 0x40) * v14) * njCos(v1C)) + M(f32, v4, 0x88));
        M(s32, vC, 0xc) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        v10 = (v10 + 1);
        vC = (vC + 16);
        v18 = (v18 - 0.015625f);
    }
    M(f32, v8, 0x4a8) = 1.0f;
    v10 = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    v18 = ((M(f32, v8, 0x40) * 1.4142135f) * 1.2f);
    v1C = (v8 + 0x448);
    *(f32 *)v1C = (M(f32, v4, 0x80) + (njCos((v10 + 0x4000)) * v18));
    M(f32, v1C, 0x8) = (M(f32, v4, 0x88) + (njSin((v10 + 0x4000)) * v18));
    M(f32, v1C, 0x4) = 0.3f;
    M(s32, v1C, 0xc) = 0;
    M(s32, v1C, 0x10) = 0;
    M(s32, v1C, 0x14) = 0;
    v1C = (v1C + 24);
    *(f32 *)v1C = (M(f32, v4, 0x80) + (njCos(v10) * v18));
    M(f32, v1C, 0x8) = (M(f32, v4, 0x88) + (njSin(v10) * v18));
    M(f32, v1C, 0x4) = 0.3f;
    M(f32, v1C, 0xc) = 1.0f;
    M(s32, v1C, 0x10) = 0;
    M(s32, v1C, 0x14) = 0;
    v1C = (v1C + 24);
    *(f32 *)v1C = (M(f32, v4, 0x80) + (njCos((v10 + 0x8000)) * v18));
    M(f32, v1C, 0x8) = (M(f32, v4, 0x88) + (njSin((v10 + 0x8000)) * v18));
    M(f32, v1C, 0x4) = 0.3f;
    M(s32, v1C, 0xc) = 0;
    M(f32, v1C, 0x10) = 1.0f;
    M(s32, v1C, 0x14) = 0;
    v1C = (v1C + 24);
    *(f32 *)v1C = (M(f32, v4, 0x80) + (njCos((v10 + 0xc000)) * v18));
    M(f32, v1C, 0x8) = (M(f32, v4, 0x88) + (njSin((v10 + 0xc000)) * v18));
    M(f32, v1C, 0x4) = 0.3f;
    M(f32, v1C, 0xc) = 1.0f;
    M(f32, v1C, 0x10) = 1.0f;
    M(s32, v1C, 0x14) = 0;
    v1C = (v8 + 0x4ac);
    v10 = (v8 + 0x6ec);
    while (((u32)v1C < v10)) {
        vC = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        v18 = ((((f32)(syRand())) / 32768.0f) * M(f32, v8, 0x40));
        v14 = ((((f32)(syRand())) / 32768.0f) * 3.0f);
        M(f32, v1C, 0xc) = njCos(vC);
        M(f32, v1C, 0x10) = (((((f32)(syRand())) / 32768.0f) * 8.0f) + 8.0f);
        M(f32, v1C, 0x14) = njSin(vC);
        *(f32 *)v1C = (M(f32, v4, 0x80) + (M(f32, v1C, 0xc) * v18));
        M(s32, v1C, 0x4) = 0;
        M(f32, v1C, 0x8) = (M(f32, v4, 0x88) + (M(f32, v1C, 0x14) * v18));
        M(f32, v1C, 0xc) = (M(f32, v1C, 0xc) * v14);
        M(f32, v1C, 0x14) = (M(f32, v1C, 0x14) * v14);
        M(s32, v1C, 0x18) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        M(s32, v1C, 0x1c) = ((((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)) + 0x10000) / 30);
        M(f32, v1C, 0x20) = (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.5f);
        v1C = (v1C + 36);
    }
}
