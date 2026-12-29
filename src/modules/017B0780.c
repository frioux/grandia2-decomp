#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_017B0780(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x14);
    if (0.0f < M(f32, v4, 0x4)) {
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        v10 = -1.0f;
        v14 = v18 = v1C = -1.0f;
        njSetConstantMaterial(((u8 *)&v10));
        njFogDisable();
        njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
        njCnkSetEasyLightIntensity(0.0f, 1.0f);
        njCnkSetEasyLight(0.0f, 1.0f, 0.0f);
        njSetTexture(M(s32, v4, 0xc));
        njCnkEasyDrawObject(M(s32, v4, 0x8));
        njFogEnable();
        v10 = v14 = v18 = v1C = 1.0f;
        njSetConstantMaterial(((u8 *)&v10));
        njControl3D(0x100);
        DrawViewSet(0);
    }
}
