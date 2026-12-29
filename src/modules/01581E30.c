#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01581E30(s32 a0, s32 a1, s32 a2) {
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    M(f32, M(s32, a1, 0xd0), 0x20) = (M(f32, a1, 0x374) * 0.95f);
    M(f32, M(s32, a1, 0xd0), 0x24) = M(f32, a1, 0x370);
    M(f32, M(s32, a1, 0xd0), 0x28) = (M(f32, a1, 0x374) * 0.95f);
    M(f32, M(s32, M(s32, a1, 0xd0), 0x2c), 0x20) = M(f32, a1, 0x374);
    M(f32, M(s32, M(s32, a1, 0xd0), 0x2c), 0x24) = M(f32, a1, 0x370);
    M(f32, M(s32, M(s32, a1, 0xd0), 0x2c), 0x28) = M(f32, a1, 0x374);
    njControl3D(0x8820);
    njSetConstantAttr(0xffffffff, 0x1900);
    v10 = (M(f32, a1, 0x36c) - 1.0f);
    v14 = v18 = v1C = 0.0f;
    njSetConstantMaterial(((u8 *)&v10));
    njSetCnkBlendMode(0x2100);
    njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
    njCnkSetGaMultiLightNum(0);
    njCnkSetGaMultiLightMatrices();
    njSetTexture((a1 + 228));
    njCnkGaMultiDrawObject(M(s32, a1, 0xd0));
    njCnkGaMultiDrawObject(M(s32, M(s32, a1, 0xd0), 0x2c));
}
