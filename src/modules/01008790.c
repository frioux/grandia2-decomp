#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlShadowTexListPtr[];
extern u8 btlFlareTexListPtr[];
extern s32 __fixunssfsi_m100(f32);

void BtlMod100Move63Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    s32 v20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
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
    if (0.0f < M(f32, v4, 0x58)) {
        if (M(f32, v4, 0x58) < 1.0f) {
            njControl3D(0x920);
            njSetConstantAttr(0xffffffff, 0x800);
            v10 = (M(f32, v4, 0x58) - 1.0f);
            v14 = v18 = v1C = 0.0f;
            njSetConstantMaterial(((u8 *)&v10));
        }
        njSetTexture(M(s32, a0, 0x24));
        v20 = (v4 + 108);
        v8 = 0;
        for (; v8 < 4; v8 = (v8 + 1), v20 = (v20 + 24)) {
            if (*(f32 *)v20 <= 0.0f) continue;
            M(f32, M(s32, a0, 0x20), 0x8) = M(f32, v20, 0x8);
            M(f32, M(s32, a0, 0x20), 0xc) = M(f32, v20, 0xc);
            M(f32, M(s32, a0, 0x20), 0x10) = M(f32, v20, 0x10);
            M(s32, M(s32, a0, 0x20), 0x18) = M(s32, v20, 0x14);
            if (!(EnvLightPickNearest((v20 + 8), a0))) {
                njCnkEasyDrawMotion(M(s32, a0, 0x20), M(s32, v4, 0x68), M(f32, v20, 0x4));
            } else {
                njCnkEasyMultiDrawMotion(M(s32, a0, 0x20), M(s32, v4, 0x68), M(f32, v20, 0x4));
            }
        }
        njSetTexture(*(s32 *)btlFlareTexListPtr);
        njSetTextureNum(0);
        njDrawTexture3DExStart(1);
        v3C = v40 = v54 = v70 = 0.0f;
        v58 = v6C = v84 = v88 = 1.0f;
        v44 = ((__fixunssfsi_m100((M(f32, v4, 0x58) * 3.2212255e+09f))) & (-0x1000000));
        v5C = v74 = v8C = v44;
        v34 = v4C = v64 = v7C = 0.02f;
        v20 = (v4 + 108);
        v8 = 0;
        for (; v8 < 4; v8 = (v8 + 1), v20 = (v20 + 24)) {
            if (*(f32 *)v20 <= 0.0f) continue;
            v30 = v48 = (M(f32, v20, 0x8) - M(f32, a0, 0x70));
            v60 = v78 = (M(f32, v20, 0x8) + M(f32, a0, 0x70));
            v38 = v68 = (M(f32, v20, 0x10) - M(f32, a0, 0x70));
            v50 = v80 = (M(f32, v20, 0x10) + M(f32, a0, 0x70));
            njDrawTexture3DExSetData(((u8 *)&v30), 4);
        }
        njDrawTexture3DExEnd();
    }
    if (M(s32, v4, 0x5c) > 0) {
        njControl3D(0x8920);
        njSetConstantAttr(0xffffffff, 0x800);
        njFogDisable();
        njSetCnkBlendMode(0x2100);
        v10 = -0.6f;
        v14 = v18 = v1C = 0.0f;
        njSetConstantMaterial(((u8 *)&v10));
        njSetTexture(*(s32 *)btlShadowTexListPtr);
        njCnkSetEasyLightColor(0.4f, 0.2f, 0.8f);
        njCnkSetEasyLightIntensity(0.0f, 1.0f);
        njCnkSetEasyLight(0.0f, 0.0f, 1.0f);
        v20 = (v4 + 204);
        v8 = 0;
        for (; v8 < M(s32, v4, 0x60); v8 = (v8 + 1), v20 = (v20 + 20)) {
            if (*(f32 *)v20 <= 0.0f) continue;
            M(f32, M(s32, a0, 0x20), 0x8) = M(f32, v20, 0x4);
            M(f32, M(s32, a0, 0x20), 0xc) = M(f32, v20, 0x8);
            M(f32, M(s32, a0, 0x20), 0x10) = M(f32, v20, 0xc);
            M(s32, M(s32, a0, 0x20), 0x18) = M(s32, v20, 0x10);
            njCnkEasyDrawMotion(M(s32, a0, 0x20), M(s32, a0, 0x28), M(f32, a0, 0x38));
        }
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njFogEnable();
    }
    v30 = v34 = v38 = v3C = 1.0f;
    njSetConstantMaterial(((u8 *)&v30));
    njControl3D(0x100);
    DrawViewSet(0);
    if (M(s32, v4, 0x44) > 0) {
        v20 = (v4 + 68);
        njFogDisable();
        njSetTexture(M(s32, v4, 0x30));
        v90 = M(f32, v20, 0x4);
        njCnkSetGaMultiAmbient(v90, v90, v90);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0x34));
        v90 = (M(f32, v20, 0x8) * 0.5f);
        njCnkSetGaMultiAmbient(v90, v90, v90);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0x3c));
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njFogEnable();
    }
}
