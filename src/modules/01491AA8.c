#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01492700(s32);
extern s32 func_01492B70(s32);
extern s32 func_014930D8(s32);
extern s32 func_01493738(s32);

void func_01491AA8(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 pad1C;
    s32 v20;
    s32 v24;
    v4 = M(s32, a0, 0x14);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    if (0.0f < M(f32, v4, 0x28)) {
        njCnkSetEasyMultiLight(3);
        njCnkSetEasyMultiLightSwitch(1, 0);
        njCnkSetEasyMultiAmbient(0.0f, 0.0f, 0.0f);
        v10 = njSin(((M(s32, v4, 0x20)) + 0x4000));
        v14 = 0;
        v18 = njCos(((M(s32, v4, 0x20)) + 0x4000));
        njCnkSetEasyMultiLightColor(2, (M(f32, v4, 0x28) * 0.5f), (M(f32, v4, 0x28) * 0.5f), (M(f32, v4, 0x28) * 0.5f));
        njCnkSetEasyMultiLightColor(3, (M(f32, v4, 0x28) * 0.5f), (M(f32, v4, 0x28) * 0.5f), (M(f32, v4, 0x28) * 0.5f));
        njCnkSetEasyMultiLightPoint(2, (M(f32, v4, 0x4) + (v10 * 4096.0f)), (M(f32, v4, 0x8) + (v14 * 4096.0f)), (M(f32, v4, 0xc) + (v18 * 4096.0f)));
        njCnkSetEasyMultiLightRange(2, 8192.0f, 8192.0f);
        njCnkSetEasyMultiLightPoint(3, (M(f32, v4, 0x4) - (v10 * 4096.0f)), (M(f32, v4, 0x8) - (v14 * 4096.0f)), (M(f32, v4, 0xc) - (v18 * 4096.0f)));
        njCnkSetEasyMultiLightRange(3, 8192.0f, 8192.0f);
        njCnkSetEasyMultiLightSwitch(2, 1);
        njCnkSetEasyMultiLightSwitch(3, 1);
        njCnkSetEasyMultiLightMatrices();
        njSetTexture(M(s32, v4, 0x44));
        M(f32, M(s32, v4, 0x40), 0x8) = M(f32, v4, 0x4);
        M(f32, M(s32, v4, 0x40), 0xc) = M(f32, v4, 0x8);
        M(f32, M(s32, v4, 0x40), 0x10) = M(f32, v4, 0xc);
        M(s32, M(s32, v4, 0x40), 0x14) = M(s32, v4, 0x1c);
        M(s32, M(s32, v4, 0x40), 0x18) = M(s32, v4, 0x20);
        M(f32, M(s32, v4, 0x40), 0x20) = M(f32, M(s32, v4, 0x40), 0x28) = M(f32, v4, 0x2c);
        M(f32, M(s32, v4, 0x40), 0x24) = M(f32, v4, 0x30);
        njCnkEasyMultiDrawObject(M(s32, v4, 0x40));
        M(f32, M(s32, v4, 0x48), 0x8) = M(f32, v4, 0x4);
        M(f32, M(s32, v4, 0x48), 0xc) = M(f32, v4, 0x8);
        M(f32, M(s32, v4, 0x48), 0x10) = M(f32, v4, 0xc);
        M(s32, M(s32, v4, 0x48), 0x18) = M(s32, v4, 0x20);
        M(f32, M(s32, v4, 0x48), 0x20) = M(f32, M(s32, v4, 0x48), 0x28) = (M(f32, v4, 0x2c) * M(f32, v4, 0x34));
        M(f32, M(s32, v4, 0x48), 0x24) = M(f32, v4, 0x30);
        njCnkEasyMultiDrawObject(M(s32, v4, 0x48));
        v24 = (v4 + 0x1ec);
        v20 = 0;
        while (v20 < 4) {
            M(f32, M(s32, v4, 0x48), 0x8) = *(f32 *)v24;
            M(f32, M(s32, v4, 0x48), 0xc) = M(f32, v24, 0x4);
            M(f32, M(s32, v4, 0x48), 0x10) = M(f32, v24, 0x8);
            njCnkEasyMultiDrawObject(M(s32, v4, 0x48));
            v20 = (v20 + 1);
            v24 = (v24 + 12);
        }
    }
    func_01492700(v4);
    func_01492B70(v4);
    func_014930D8(v4);
    njFogEnable();
    func_01493738(v4);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    DrawViewSet(0);
}
