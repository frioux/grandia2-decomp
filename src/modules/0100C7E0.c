#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_01010340[];
extern s32 __fixunssfsi_m100(f32);

void BtlMod100Move64Draw(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    f32 v10[4];
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    f32 v30[4];
    f32 v40[4];
    s32 v50;
    s32 pad54;
    s32 pad58;
    s32 pad5C;
    f32 v60[4];
    f32 v70[4];
    v4 = M(s32, a0, 0x118);
    if (!((M(s32, v4, 0x78) <= 0) || !(M(s32, v4, 0x7c)))) {
        v8 = (v4 + 120);
        njPushMatrixEx();
        njTranslate(0, M(f32, v8, 0xc), M(f32, v8, 0x10), M(f32, v8, 0x14));
        njRotateY(0, ((s32)(M(f32, v8, 0x1c))));
        njRotateX(0, ((s32)(M(f32, v8, 0x20))));
        njTranslate(0, 0.0f, 0.0f, -5e+01f);
        njCnkEasyDrawObject((v8 + 36));
        njPopMatrixEx();
    }
    njFogDisable();
    if (M(s32, v4, 0xe4) > 0) {
        njSetTexture(M(s32, v4, 0x8));
        vC = (M(f32, v4, 0xe8) * 0.5f);
        njCnkSetGaMultiAmbient(vC, vC, vC);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0xc));
    }
    if (!((M(s32, v4, 0x78) <= 0) || !(0.0f < M(f32, v4, 0xd0)))) {
        v8 = (v4 + 120);
        vC = 0.29411763f;
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njSetTexture((v4 + 64));
        njQuadTextureStart(1);
        *(s32 *)&v10[3] = 4;
        v10[0] = v10[1] = M(f32, v8, 0x60);
        *(s32 *)&v10[2] = M(s32, v8, 0x64);
        njSetQuadTexture(1, (((__fixunssfsi_m100(((M(f32, v8, 0x58) * 4.0265318e+09f) * M(f32, v8, 0x5c)))) & (-0x1000000)) + 0xffffff));
        BtlSpriteDraw3d(((u8 *)v10), D_01010340, M(f32, v8, 0xc), M(f32, v8, 0x10), M(f32, v8, 0x14), vC);
        v10[0] = v10[1] = (M(f32, v8, 0x60) * 0.4f);
        *(s32 *)&v10[2] = ((M(s32, v8, 0x64)) + 0x7000);
        njSetQuadTexture(1, (((__fixunssfsi_m100(((M(f32, v8, 0x58) * 2.1474836e+09f) * M(f32, v8, 0x5c)))) & (-0x1000000)) + 0xffffff));
        BtlSpriteDraw3d(((u8 *)v10), D_01010340, M(f32, v8, 0xc), M(f32, v8, 0x10), M(f32, v8, 0x14), vC);
        njQuadTextureEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
    }
    njFogEnable();
    njCnkSetEasyLightColor(1.5f, 0.8f, 0.2f);
    njCnkSetEasyLightIntensity(1.2f, 0.1f);
    *(s32 *)&v30[0] = 0;
    v30[1] = 1.0f;
    *(s32 *)&v30[2] = 0;
    njCalcVector(0, ((u8 *)v30), ((u8 *)v40));
    njCnkSetEasyLight(v40[0], v40[1], v40[2]);
    v8 = (v4 + 0x13c);
    v50 = 0;
    for (; v50 < 0x100; v50 = (v50 + 1), v8 = (v8 + 32)) {
        if (*(f32 *)v8 <= 0.0f) continue;
        M(f32, M(s32, v4, 0x3c), 0x8) = M(f32, v8, 0x4);
        M(f32, M(s32, v4, 0x3c), 0xc) = M(f32, v8, 0x8);
        M(f32, M(s32, v4, 0x3c), 0x10) = M(f32, v8, 0xc);
        M(s32, M(s32, v4, 0x3c), 0x14) = M(s32, v8, 0x14);
        M(s32, M(s32, v4, 0x3c), 0x18) = M(s32, v8, 0x18);
        M(s32, M(s32, v4, 0x3c), 0x1c) = M(s32, v8, 0x1c);
        M(f32, M(s32, v4, 0x3c), 0x20) = M(f32, M(s32, v4, 0x3c), 0x24) = M(f32, M(s32, v4, 0x3c), 0x28) = *(f32 *)v8;
        njCnkEasyDrawObject(M(s32, v4, 0x3c));
    }
    DrawViewSet(0);
    njControl3D(0x920);
    njSetConstantAttr(0xffffffff, 0x800);
    v50 = (v4 + 236);
    njSetTexture(M(s32, v4, 0x10));
    v8 = 0;
    for (; v8 < 10; v8 = (v8 + 1), v50 = (v50 + 8)) {
        if (*(s32 *)v50 <= 0) continue;
        v60[0] = (M(f32, v50, 0x4) - 1.0f);
        v60[1] = v60[2] = v60[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v60));
        njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v8].a);
    }
    v70[0] = v70[1] = v70[2] = v70[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v70));
    njControl3D(0x100);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
