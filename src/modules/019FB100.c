#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 __fixunssfsi_m19F(f32);

void BtlMod19FUnit4Attack2Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    f32 v24;
    f32 v28;
    f32 v2C;
    f32 v30;
    f32 v34;
    f32 v38;
    f32 v3C;
    f32 v40;
    s32 v44;
    f32 v48;
    f32 v4C;
    f32 v50;
    f32 v54;
    f32 v58;
    s32 v5C;
    f32 v60;
    f32 v64;
    f32 v68;
    f32 v6C;
    f32 v70;
    s32 v74;
    f32 v78;
    f32 v7C;
    f32 v80;
    f32 v84;
    f32 v88;
    s32 v8C;
    f32 v90;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x394)) {
        DrawViewSet(1);
        njSetTexture(M(s32, v4, 0x20));
        M(f32, M(s32, v4, 0x2c), 0x8) = (M(f32, a0, 0x80) + M(f32, a0, 0x98));
        M(f32, M(s32, v4, 0x2c), 0xc) = (M(f32, a0, 0x84) + M(f32, a0, 0x9c));
        M(f32, M(s32, v4, 0x2c), 0x10) = (M(f32, a0, 0x88) + M(f32, a0, 0xa0));
        M(s32, M(s32, v4, 0x2c), 0x14) = M(s32, a0, 0xa4);
        M(s32, M(s32, v4, 0x2c), 0x18) = M(s32, a0, 0xa8);
        M(s32, M(s32, v4, 0x2c), 0x1c) = M(s32, a0, 0xac);
        njCnkEasyDrawMotion(M(s32, v4, 0x2c), M(s32, v4, 0x30), M(f32, a0, 0x38));
    }
    if (M(s32, v4, 0x5c) > 0) {
        njSetTexture(M(s32, v4, 0x20));
        DrawViewSet(1);
        v8 = ((M(s32, a0, 0x118)) + 92);
        M(f32, M(s32, v4, 0x24), 0x8) = M(f32, v8, 0x8);
        M(f32, M(s32, v4, 0x24), 0xc) = M(f32, v8, 0xc);
        M(f32, M(s32, v4, 0x24), 0x10) = M(f32, v8, 0x10);
        M(s32, M(s32, v4, 0x24), 0x18) = M(s32, v8, 0x18);
        njCnkEasyDrawMotion(M(s32, v4, 0x24), M(s32, v4, 0x28), M(f32, v8, 0x1c));
    }
    v8 = ((M(s32, a0, 0x118)) + 128);
    njCnkSetGaMultiAmbient(1.0f, 1.0f, 1.0f);
    njCnkSetGaMultiLightNum(0);
    njCnkSetGaMultiLightMatrices();
    njControl3D(0x920);
    njSetConstantAttr(0xffffffff, 0x800);
    vC = 0;
    for (; vC < 32; vC = (vC + 1), v8 = (v8 + 24)) {
        if (*(f32 *)v8 <= 0.0f) continue;
        v10 = (*(f32 *)v8 - 1.0f);
        v14 = v18 = v1C = 0.0f;
        njSetConstantMaterial(((u8 *)&v10));
        M(f32, M(s32, v4, 0xc), 0x8) = M(f32, M(s32, v4, 0x10), 0x8) = M(f32, M(s32, v4, 0x18), 0x8) = M(f32, M(s32, v4, 0x1c), 0x8) = M(f32, v8, 0x8);
        M(f32, M(s32, v4, 0xc), 0xc) = M(f32, M(s32, v4, 0x10), 0xc) = M(f32, M(s32, v4, 0x18), 0xc) = M(f32, M(s32, v4, 0x1c), 0xc) = M(f32, v8, 0xc);
        M(f32, M(s32, v4, 0xc), 0x10) = M(f32, M(s32, v4, 0x10), 0x10) = M(f32, M(s32, v4, 0x18), 0x10) = M(f32, M(s32, v4, 0x1c), 0x10) = M(f32, v8, 0x10);
        M(s32, M(s32, v4, 0xc), 0x18) = M(s32, M(s32, v4, 0x10), 0x18) = M(s32, M(s32, v4, 0x18), 0x18) = M(s32, M(s32, v4, 0x1c), 0x18) = M(s32, v8, 0x14);
        M(f32, M(s32, v4, 0xc), 0x20) = M(f32, M(s32, v4, 0xc), 0x24) = M(f32, M(s32, v4, 0xc), 0x28) = M(f32, M(s32, v4, 0x10), 0x20) = M(f32, M(s32, v4, 0x10), 0x24) = M(f32, M(s32, v4, 0x10), 0x28) = M(f32, M(s32, v4, 0x18), 0x20) = M(f32, M(s32, v4, 0x18), 0x24) = M(f32, M(s32, v4, 0x18), 0x28) = M(f32, M(s32, v4, 0x1c), 0x20) = M(f32, M(s32, v4, 0x1c), 0x24) = M(f32, M(s32, v4, 0x1c), 0x28) = M(f32, v8, 0x4);
        njSetTexture(M(s32, v4, 0x8));
        njCnkGaMultiDrawObject(M(s32, v4, 0xc));
        njCnkGaMultiDrawObject(M(s32, v4, 0x10));
        njSetTexture(M(s32, v4, 0x14));
        njCnkGaMultiDrawObject(M(s32, v4, 0x18));
        njCnkGaMultiDrawObject(M(s32, v4, 0x1c));
    }
    v20 = v24 = v28 = v2C = 1.0f;
    njSetConstantMaterial(((u8 *)&v20));
    njControl3D(0x100);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    DrawViewSet(0);
    if (0.0f < M(f32, v4, 0x380)) {
        vC = (v4 + 0x380);
        njSetTexture((v4 + 64));
        njSetTextureNum(0);
        njDrawTexture3DExStart(1);
        v3C = v6C = v40 = v58 = 0.0f;
        v54 = v84 = v70 = v88 = 1.0f;
        v34 = v4C = v64 = v7C = 0.05f;
        v44 = v5C = v74 = v8C = (((__fixunssfsi_m19F((*(f32 *)vC * 4.27819e+09f))) & (-0x1000000)) + 0xffffff);
        v90 = (M(f32, vC, 0x8) * 2.5e+02f);
        v30 = v60 = (M(f32, vC, 0xc) - v90);
        v38 = v50 = (M(f32, vC, 0x10) - v90);
        v48 = v78 = (M(f32, vC, 0xc) + v90);
        v68 = v80 = (M(f32, vC, 0x10) + v90);
        njDrawTexture3DExSetData(((u8 *)&v30), 4);
        njDrawTexture3DExEnd();
    }
}
