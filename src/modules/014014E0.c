#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;


void func_014014E0(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20;
    s32 v24;
    s32 v28;
    s32 v2C;
    s16 v30;
    s16 v32;
    s16 v34;
    s16 v36;
    s16 v38;
    s16 v3A;
    s16 v3C;
    s16 v3E;
    s16 v40;
    s16 v42;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    f32 v50[4];
    s32 v60;
    s32 v64;
    s32 pad68;
    s32 pad6C;
    f32 v70[4];
    f32 v80[4];
    f32 v90;
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v50[1] = v50[2] = v50[3] = 1.0f;
    v32 = 128;
    v30 = 128;
    v34 = v36 = (v30 >> 1);
    v3A = 0;
    v38 = 0;
    v3E = 255;
    v3C = 255;
    v42 = 0;
    v28 = (v4 + 204);
    v2C = ((u8 *)&v30);
    v24 = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
    v60 = (v4 + 0x114);
    v64 = (v4 + 0xd14);
    while ((u32)v60 < v64) {
        if (0.0f < M(f32, v60, 0x10)) {
            v50[0] = M(f32, v60, 0x10);
            njSetConstantMaterial(((u8 *)v50));
            njControl3D(32);
            v40 = (((M(s32, v60, 0xc)) >> 1) % 16);
            v10[3] = v20 = (M(f32, v60, 0x14) * (((((f32)syRand()) / 32768.0f) * 0.25f) + 0.75f));
            *(Block12 *)((u8 *)v10) = *(Block12 *)v60;
            njDrawSprite3D(((u8 *)v10), 0, 51);
        }
        v60 = (v60 + 24);
    }
    njControl3D(0x820);
    njSetConstantAttr(0xffffffff, 0x1800);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v80[0] = 0;
    *(s32 *)&v80[1] = 0;
    *(s32 *)&v80[2] = 0;
    *(s32 *)&v80[3] = 0;
    njSetTexture(M(s32, v4, 0xd8));
    v64 = (v4 + 0xd14);
    v90 = (M(f32, v4, 0xf8) / 5.6e+02f);
    if (0.0f < M(f32, v64, 0x18)) {
        M(f32, M(s32, v4, 0xd4), 0x8) = M(f32, v64, 0x8);
        M(s32, M(s32, v4, 0xd4), 0xc) = 0;
        M(f32, M(s32, v4, 0xd4), 0x10) = M(f32, v64, 0x10);
        M(s32, M(s32, v4, 0xd4), 0x14) = 0;
        M(s32, M(s32, v4, 0xd4), 0x18) = M(s32, v64, 0x14);
        M(s32, M(s32, v4, 0xd4), 0x1c) = 0;
        M(f32, M(s32, v4, 0xd4), 0x20) = v90;
        M(f32, M(s32, v4, 0xd4), 0x24) = v90;
        M(f32, M(s32, v4, 0xd4), 0x28) = v90;
        v80[0] = (M(f32, v64, 0x18) - 1.0f);
        njSetConstantMaterial(((u8 *)v80));
        njCnkSetEasyMultiAmbient(0.5f, 0.5f, 0.5f);
        njCnkSetEasyMultiLight(0);
        njCnkSetEasyMultiLightMatrices();
        njCnkEasyMultiDrawObject(M(s32, v4, 0xd4));
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v70[0] = v70[1] = v70[2] = v70[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v70));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
