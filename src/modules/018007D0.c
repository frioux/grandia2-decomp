#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_018007D0(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    s32 v20;
    s32 v24;
    v4 = M(s32, a0, 0x14);
    if (0.0f < M(f32, v4, 0x4)) {
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        v10[0] = (M(f32, v4, 0x4) + -1.0f);
        v10[1] = v10[2] = v10[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v10));
        njFogDisable();
        njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
        njCnkSetEasyLightIntensity(0.0f, 1.0f);
        njCnkSetEasyLight(0.0f, 1.0f, 0.0f);
        njSetTexture(M(s32, v4, 0xc));
        v24 = ((*(s32 *)btlUnitsPtr) + (*(s32 *)(M(s32, a0, 0x18)) < 4 ? 0x950 : 0));
        v20 = (*(s32 *)(M(s32, a0, 0x18)) < 4 ? 8 : 4);
        while (v20 > 0) {
            if (M(s32, v24, 0x48) >= 64) {
                M(f32, M(s32, v4, 0x8), 0x8) = M(f32, v24, 0x80);
                M(s32, M(s32, v4, 0x8), 0xc) = 0;
                M(f32, M(s32, v4, 0x8), 0x10) = M(f32, v24, 0x88);
                njCnkEasyDrawObject(M(s32, v4, 0x8));
            }
            v20 = (v20 - 1);
            v24 = (v24 + 0x254);
        }
        njFogEnable();
        v10[0] = v10[1] = v10[2] = v10[3] = 1.0f;
        njSetConstantMaterial(((u8 *)v10));
        njControl3D(0x100);
        DrawViewSet(0);
    }
}
