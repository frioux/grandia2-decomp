#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlLightPtr[];

void BtlMod120Move2Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    f32 v30[4];
    f32 v40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    f32 v50[4];
    v4 = M(s32, a0, 0x118);
    DrawViewSet(1);
    njSetTexture((v4 + 32));
    v8 = (v4 + 72);
    vC = (v4 + 0x448);
    while ((u32)v8 < vC) {
        M(f32, M(s32, v4, 0x8), 0x8) = *(f32 *)v8;
        M(f32, M(s32, v4, 0x8), 0xc) = M(f32, v8, 0x4);
        M(f32, M(s32, v4, 0x8), 0x10) = M(f32, v8, 0x8);
        M(s32, M(s32, v4, 0x8), 0x18) = M(s32, v8, 0xc);
        njCnkEasyDrawMotion(M(s32, v4, 0x8), M(s32, v4, 0xc), M(f32, v4, 0x44));
        v8 = (v8 + 16);
    }
    DrawViewSet(0);
    if (1.0f < M(f32, v4, 0x44)) {
        if (0.0f < M(f32, v4, 0x4a8)) {
            v14 = ((((u32)(M(f32, v4, 0x4a8) * 127.0f)) * 0x1000000) | 0xffffff);
            v10 = (v4 + 0x448);
            M(s32, v10, 0x14) = v14;
            v10 = (v10 + 24);
            M(s32, v10, 0x14) = v14;
            v10 = (v10 + 24);
            M(s32, v10, 0x14) = v14;
            v10 = (v10 + 24);
            M(s32, v10, 0x14) = v14;
            njSetTexture((v4 + 52));
            njSetTextureNum(0);
            njDrawTexture3D((v4 + 0x448), 4, 1);
        }
        v30[0] = v30[1] = v30[2] = v30[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v30));
        njSetConstantAttr(0xffffffff, 0x1800);
        njControl3D(32);
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
        njCnkSetGaMultiLightNum(1);
        *(Block12 *)((u8 *)v50) = M(Block12, *(s32 *)btlLightPtr, 60);
        njUnitVector(((u8 *)v50));
        njCnkSetGaMultiLightVector(v50[0], v50[1], v50[2]);
        njCnkSetGaMultiLightSpecular(1, 1);
        njCnkSetGaMultiLightSpecularIntensity(1, 1.1f);
        njCnkSetGaMultiLightAlpha(1, 1.0f);
        njCnkSetGaMultiExtraColorSwitch(0);
        func_0025E0B8(0);
        njSetTexture((v4 + 32));
        njSetTextureNum(0);
        v14 = (v4 + 0x4ac);
        v10 = (v4 + 0x6ec);
        while ((u32)v14 < v10) {
            if (0.0f < M(f32, v14, 0x20)) {
                M(f32, M(s32, v4, 0x10), 0x8) = *(f32 *)v14;
                M(f32, M(s32, v4, 0x10), 0xc) = M(f32, v14, 0x4);
                M(f32, M(s32, v4, 0x10), 0x10) = M(f32, v14, 0x8);
                M(f32, M(s32, v4, 0x10), 0x20) = M(f32, M(s32, v4, 0x10), 0x24) = M(f32, M(s32, v4, 0x10), 0x28) = M(f32, v14, 0x20);
                M(s32, M(s32, v4, 0x10), 0x14) = M(s32, v14, 0x18);
                M(s32, M(s32, v4, 0x10), 0x18) = ((s32)((((double)atan2f(M(f32, v14, 0xc), M(f32, v14, 0x14))) * 65536.0) / 6.283184));
                M(s32, M(s32, v4, 0x10), 0x1c) = 0;
                v40 = (1.1f / M(f32, v14, 0x20));
                njCnkSetGaMultiLightColor(1, v40, v40, v40);
                njCnkSetGaMultiLightMatrices();
                njCnkGaMultiDrawObject(M(s32, v4, 0x10));
            }
            v14 = (v14 + 36);
        }
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v20[0] = v20[1] = v20[2] = v20[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v20));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
