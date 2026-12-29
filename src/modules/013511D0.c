#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod135MoveDraw(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20[4];
    s32 v30;
    s32 v34;
    f32 v38;
    v4 = M(s32, a0, 0x118);
    if (0.0f < M(f32, v4, 0xd0)) {
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        v10[0] = (M(f32, v4, 0xd0) - 1.0f);
        v10[1] = v10[2] = v10[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v10));
        M(f32, M(s32, v4, 0x8), 0x8) = M(f32, v4, 0xb4);
        M(f32, M(s32, v4, 0x8), 0xc) = M(f32, v4, 0xb8);
        M(f32, M(s32, v4, 0x8), 0x10) = M(f32, v4, 0xbc);
        M(s32, M(s32, v4, 0x8), 0x14) = M(s32, v4, 0xc0);
        if (!(EnvLightPickNearest((v4 + 180), a0))) {
            njCnkEasyDrawObject(M(s32, v4, 0x8));
            DrawViewSet(0);
        } else {
            njCnkEasyMultiDrawObject(M(s32, v4, 0x8));
        }
        v20[0] = v20[1] = v20[2] = v20[3] = 1.0f;
        njSetConstantMaterial(((u8 *)v20));
        njControl3D(0x100);
    }
    njFogDisable();
    v30 = (v4 + 72);
    njSetTexture(M(s32, v4, 0xc));
    njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
    njCnkSetGaMultiLightNum(0);
    njCnkSetGaMultiLightMatrices();
    v34 = 0;
    for (; v34 < 5; v34 = (v34 + 1), v30 = (v30 + 8)) {
        if (*(s32 *)v30 <= 0) continue;
        njCnkGaMultiDrawObject(((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[v34].a);
    }
    njSetTexture(M(s32, v4, 0x24));
    v30 = (v4 + 72);
    v34 = 0;
    for (; v34 < 5; v34 = (v34 + 1), v30 = (v30 + 8)) {
        if (*(s32 *)v30 <= 0) continue;
        v38 = (M(f32, v30, 0x4) * 0.5f);
        njCnkSetGaMultiAmbient(v38, v38, v38);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[v34].a);
    }
    njFogEnable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
