#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod193Sprite3[];

void BtlMod193Unit4Attack1ProcBDraw(s32 a0) {
    s32 v4;
    f32 v8;
    s32 vC;
    f32 v10[4];
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    f32 v40[4];
    f32 v50[4];
    f32 v60[4];
    f32 v70[4];
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    if (M(s32, v4, 0x74) > 0) {
        njSetTexture(M(s32, v4, 0x8));
        v8 = (M(f32, v4, 0x78) * 0.5f);
        njCnkSetGaMultiAmbient(v8, v8, v8);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0xc));
    }
    if (0.0f < M(f32, v4, 0xec)) {
        njSetTexture(M(s32, v4, 0x3c));
        v8 = M(f32, v4, 0xec);
        njCnkSetGaMultiAmbient(v8, v8, v8);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        M(f32, M(s32, v4, 0x40), 0x20) = M(f32, M(s32, v4, 0x40), 0x24) = M(f32, M(s32, v4, 0x40), 0x28) = M(f32, v4, 0xf0);
        njCnkGaMultiDrawObject(M(s32, v4, 0x40));
    }
    if (M(s32, v4, 0xcc) > 0) {
        vC = (v4 + 204);
        v8 = 0.29411763f;
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njSetTexture((v4 + 72));
        njQuadTextureStart(1);
        v10[0] = v10[1] = 1.0f;
        *(s32 *)&v10[3] = 4;
        *(s32 *)&v10[2] = 0;
        v30.w = 0xffffffff;
        v30.sb[3] = ((s32)(M(f32, vC, 0x4) * 255.0f));
        njSetQuadTexture(M(s32, vC, 0x1c), v30.w);
        BtlSpriteDraw3d(((u8 *)v10), gFxMod193Sprite3, M(f32, vC, 0x10), M(f32, vC, 0x14), M(f32, vC, 0x18), v8);
        njQuadTextureEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
    }
    njFogEnable();
    njCnkSetEasyLightColor(1.2f, 0.6f, 2.0f);
    njCnkSetEasyLightIntensity(1.1f, 0.05f);
    *(s32 *)&v40[0] = 0;
    v40[1] = 1.0f;
    *(s32 *)&v40[2] = 0;
    njCalcVector(0, ((u8 *)v40), ((u8 *)v50));
    njCnkSetEasyLight(v50[0], v50[1], v50[2]);
    v30.w = (v4 + 252);
    vC = 0;
    for (; vC < 0x100; vC = (vC + 1), v30.w = (v30.w + 32)) {
        if (*(f32 *)v30.w <= 0.0f) continue;
        M(f32, M(s32, v4, 0x44), 0x8) = M(f32, v30.w, 0x4);
        M(f32, M(s32, v4, 0x44), 0xc) = M(f32, v30.w, 0x8);
        M(f32, M(s32, v4, 0x44), 0x10) = M(f32, v30.w, 0xc);
        M(s32, M(s32, v4, 0x44), 0x14) = M(s32, v30.w, 0x14);
        M(s32, M(s32, v4, 0x44), 0x18) = M(s32, v30.w, 0x18);
        M(s32, M(s32, v4, 0x44), 0x1c) = M(s32, v30.w, 0x1c);
        M(f32, M(s32, v4, 0x44), 0x20) = M(f32, M(s32, v4, 0x44), 0x24) = M(f32, M(s32, v4, 0x44), 0x28) = *(f32 *)v30.w;
        njCnkEasyDrawObject(M(s32, v4, 0x44));
    }
    DrawViewSet(0);
    njControl3D(0x920);
    njSetConstantAttr(0xffffffff, 0x800);
    v30.w = (v4 + 124);
    njSetTexture(M(s32, v4, 0x10));
    vC = 0;
    for (; vC < 10; vC = (vC + 1), v30.w = (v30.w + 8)) {
        if (*(s32 *)v30.w <= 0) continue;
        v60[0] = (M(f32, v30.w, 0x4) - 1.0f);
        v60[1] = v60[2] = v60[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v60));
        njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[vC].a);
    }
    v70[0] = v70[1] = v70[2] = v70[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v70));
    njControl3D(0x100);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
