#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];
extern f32 func_014B0AA8(s32);
extern s32 func_014B0DF8(s32, s32, s32);
extern s32 func_014B1C80(s32, s32, f32, f32);

void func_014B1378(s32 a0, s32 a1) {
    s32 v8;
    f32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20;
    f32 v24;
    f32 v28;
    if (!(M(s32, a0, 0x8))) return;
    vC = (func_014B0AA8(M(s32, a0, 0x4)) * 0.5f);
    v10 = M(s32, a0, 0x8);
    M(f32, M(s32, a1, 0x4), 0x8) = M(f32, v10, 0x80);
    M(s32, M(s32, a1, 0x4), 0xc) = 0;
    M(f32, M(s32, a1, 0x4), 0x10) = M(f32, v10, 0x88);
    func_014B0DF8(a1, M(s32, a0, 0x220), M(s32, a0, 0x224));
    njCnkSetEasyMultiLight(3);
    v20 = (M(f32, M(s32, a0, 0x8), 0x80) - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
    v24 = (M(f32, M(s32, a0, 0x8), 0x84) - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
    v28 = (M(f32, M(s32, a0, 0x8), 0x88) - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
    njUnitVector(((u8 *)&v20));
    njCnkSetEasyMultiAmbient(0.0f, 0.0f, 0.0f);
    njCnkSetEasyMultiLightSwitch(1, 0);
    func_002578D0(1, v20, v24, v28);
    njCnkSetEasyMultiLightColor(2, vC, vC, vC);
    njCnkSetEasyMultiLightPoint(2, (M(f32, v10, 0x80) + (v20 * 4096.0f)), (M(f32, v10, 0x84) + (v24 * 4096.0f)), (M(f32, v10, 0x88) + (v28 * 4096.0f)));
    njCnkSetEasyMultiLightRange(2, 8192.0f, 8192.0f);
    njCnkSetEasyMultiLightSwitch(2, 1);
    njCnkSetEasyMultiLightColor(3, vC, vC, vC);
    njCnkSetEasyMultiLightPoint(3, (M(f32, v10, 0x80) - (v20 * 4096.0f)), (M(f32, v10, 0x84) - (v24 * 4096.0f)), (M(f32, v10, 0x88) - (v28 * 4096.0f)));
    njCnkSetEasyMultiLightRange(3, 8192.0f, 8192.0f);
    njCnkSetEasyMultiLightSwitch(3, 1);
    njCnkSetEasyMultiLightMatrices();
    njSetTexture(M(s32, a1, 0x8));
    njCnkEasyMultiDrawObject(M(s32, a1, 0x4));
    v8 = 0;
    while (((u32)v8 < 12)) {
        func_014B1C80((s32)((u8 *)&((struct { u8 pad[12]; struct { u8 b[44]; } e[1]; } *)a0)->e[v8]), (a1 + 32), M(f32, M(s32, a0, 0x8), 0x80), M(f32, M(s32, a0, 0x8), 0x88));
        v8 = (v8 + 1);
    }
}
