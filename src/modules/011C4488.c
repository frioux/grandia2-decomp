#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];

void func_011C4488(s32 a0, s32 a1) {
    s32 v8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 pad1C;
    f32 v20;
    f32 v24;
    f32 v28;
    f32 v2C;
    s32 v30;
    s32 v34;
    s32 v38;
    f32 v3C;
    v30 = (a1 + 0x1a4);
    njSetConstantAttr(0xffffffff, 0x1800);
    njControl3D(0x810);
    v20 = v24 = v28 = v2C = 1.0f;
    njSetConstantMaterial(((u8 *)&v20));
    v8 = M(s32, a1, 0x1c);
    M(s32, v8, 0x1c) = 0;
    v34 = (v30 + 24);
    v38 = (v30 + 0x498);
    while (((u32)v34 < v38)) {
        if (0.0f < M(f32, v34, 0x20)) {
            M(f32, v8, 0x8) = *(f32 *)v34;
            M(f32, v8, 0xc) = M(f32, v34, 0x4);
            M(f32, v8, 0x10) = M(f32, v34, 0x8);
            M(f32, v8, 0x20) = M(f32, v8, 0x24) = M(f32, v8, 0x28) = M(f32, v34, 0x20);
            M(s32, v8, 0x14) = M(s32, v34, 0x18);
            M(s32, v8, 0x18) = ((s32)((((double)(atan2f(M(f32, v34, 0xc), M(f32, v34, 0x14)))) * 65536.0) / 6.283184));
            v10 = (M(f32, v8, 0x8) - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
            v14 = (M(f32, v8, 0xc) - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
            v18 = (M(f32, v8, 0x10) - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
            njUnitVector(((u8 *)&v10));
            v3C = (1.0f / M(f32, v34, 0x20));
            njCnkSetEasyMultiLight(3);
            njCnkSetEasyMultiLightSwitch(1, 0);
            njCnkSetEasyMultiLightSwitch(2, 1);
            njCnkSetEasyMultiLightSwitch(3, 1);
            njCnkSetEasyMultiLightPoint(2, (M(f32, v8, 0x8) + (v10 * 4096.0f)), (M(f32, v8, 0xc) + (v14 * 4096.0f)), (M(f32, v8, 0x10) + (v18 * 4096.0f)));
            njCnkSetEasyMultiLightPoint(3, (M(f32, v8, 0x8) - (v10 * 4096.0f)), (M(f32, v8, 0xc) - (v14 * 4096.0f)), (M(f32, v8, 0x10) - (v18 * 4096.0f)));
            njCnkSetEasyMultiLightColor(2, v3C, v3C, v3C);
            njCnkSetEasyMultiLightColor(3, v3C, v3C, v3C);
            njCnkSetEasyMultiLightRange(2, 8192.0f, 8192.0f);
            njCnkSetEasyMultiLightRange(3, 8192.0f, 8192.0f);
            njCnkSetEasyMultiAmbient(0.5f, 0.5f, 0.5f);
            njCnkSetEasyMultiLightMatrices();
            njCnkEasyMultiDrawObject(v8);
        }
        v34 = (v34 + 36);
    }
}
