#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlLightPtr[];
extern u8 gFxMod167Sprite[];

void FxMod167Draw(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20[4];
    s32 v30;
    s32 v34;
    s32 pad38;
    s32 pad3C;
    f32 v40[4];
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v50;
    s32 pad54;
    s32 pad58;
    s32 pad5C;
    f32 v60[4];
    s32 pad70;
    s32 pad74;
    s32 pad78;
    s32 pad7C;
    f32 v80;
    v4 = M(s32, a0, 0x14);
    njControl3D(0x920);
    njSetConstantAttr(0xffffffff, 0x800);
    v10[0] = ((M(f32, v4, 0x20) * 1.3f) - 1.0f);
    v10[1] = v10[2] = v10[3] = 0.0f;
    njSetConstantMaterial(((u8 *)v10));
    njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
    njCnkSetGaMultiLightNum(1);
    *(Block12 *)((u8 *)v20) = M(Block12, *(s32 *)btlLightPtr, 60);
    njUnitVector(((u8 *)v20));
    njCnkSetGaMultiLightVector(v20[0], v20[1], v20[2]);
    njCnkSetGaMultiLightColor(1, (M(f32, v4, 0x20) * 1.1f), (M(f32, v4, 0x20) * 1.1f), (M(f32, v4, 0x20) * 1.1f));
    njCnkSetGaMultiLightSpecular(1, 1);
    njCnkSetGaMultiLightSpecularIntensity(1, (M(f32, v4, 0x20) * 1.1f));
    njCnkSetGaMultiLightAlpha(1, M(f32, v4, 0x20));
    njCnkSetGaMultiExtraColorSwitch(0);
    func_0025E0B8(0);
    njCnkSetGaMultiLightMatrices();
    njSetTexture(*(s32 *)v4);
    v30 = (v4 + 0x3f8);
    v34 = 0;
    while (v34 < 11) {
        if (*(s32 *)v30 > 0) {
            if (*(s32 *)v30 < 3) {
                M(f32, M(s32, v4, 0x4), 0x8) = M(f32, v30, 0x4);
                M(f32, M(s32, v4, 0x4), 0xc) = M(f32, v30, 0x8);
                M(f32, M(s32, v4, 0x4), 0x10) = M(f32, v30, 0xc);
                M(s32, M(s32, v4, 0x4), 0x14) = M(s32, v30, 0x10);
                M(s32, M(s32, v4, 0x4), 0x18) = M(s32, v30, 0x14);
                M(f32, M(s32, M(s32, v4, 0x4), 0x2c), 0x10) = M(f32, v30, 0x18);
                M(f32, M(s32, M(s32, v4, 0x4), 0x2c), 0x24) = M(f32, v30, 0x1c);
                njCnkGaMultiDrawObject(M(s32, v4, 0x4));
            } else {
                M(f32, M(s32, v4, 0x8), 0x8) = M(f32, v30, 0x4);
                M(f32, M(s32, v4, 0x8), 0xc) = M(f32, v30, 0x8);
                M(f32, M(s32, v4, 0x8), 0x10) = M(f32, v30, 0xc);
                M(s32, M(s32, v4, 0x8), 0x14) = M(s32, v30, 0x10);
                M(s32, M(s32, v4, 0x8), 0x18) = M(s32, v30, 0x14);
                M(f32, M(s32, M(s32, v4, 0x8), 0x2c), 0x10) = M(f32, v30, 0x18);
                M(f32, M(s32, M(s32, v4, 0x8), 0x2c), 0x24) = M(f32, v30, 0x1c);
                njCnkGaMultiDrawObject(M(s32, v4, 0x8));
                M(f32, M(s32, v4, 0xc), 0x8) = M(f32, v30, 0x20);
                M(f32, M(s32, v4, 0xc), 0xc) = M(f32, v30, 0x24);
                M(f32, M(s32, v4, 0xc), 0x10) = M(f32, v30, 0x28);
                M(s32, M(s32, v4, 0xc), 0x14) = M(s32, v30, 0x3c);
                M(s32, M(s32, v4, 0xc), 0x18) = M(s32, v30, 0x44);
                M(s32, M(s32, v4, 0xc), 0x1c) = M(s32, v30, 0x4c);
                M(f32, M(s32, v4, 0xc), 0x20) = M(f32, M(s32, v4, 0xc), 0x24) = M(f32, M(s32, v4, 0xc), 0x28) = M(f32, v30, 0x38);
                njCnkGaMultiDrawObject(M(s32, v4, 0xc));
            }
        }
        v34 = (v34 + 1);
        v30 = (v30 + 84);
    }
    v34 = (v4 + 0x794);
    if (*(s32 *)v34 >= 2) {
        M(f32, M(s32, v4, 0x10), 0x8) = M(f32, v34, 0x8);
        M(f32, M(s32, v4, 0x10), 0xc) = M(f32, v34, 0xc);
        M(f32, M(s32, v4, 0x10), 0x10) = M(f32, v34, 0x10);
        M(s32, M(s32, v4, 0x10), 0x14) = M(s32, v34, 0x14);
        M(s32, M(s32, v4, 0x10), 0x18) = M(s32, v34, 0x18);
        M(f32, M(s32, M(s32, v4, 0x10), 0x2c), 0x24) = M(f32, v34, 0x20);
        v30 = M(s32, M(s32, M(s32, v4, 0x10), 0x2c), 0x30);
        while (v30) {
            M(f32, v30, 0x24) = M(f32, v34, 0x20);
            v30 = M(s32, v30, 0x30);
        }
        njCnkGaMultiDrawObject(M(s32, v4, 0x10));
    }
    v40[0] = v40[1] = v40[2] = v40[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v40));
    njControl3D(0x100);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    njSetTexture((v4 + 48));
    njQuadTextureStart(1);
    (*(s32 (**)(s32, u32))njSetQuadTextureSlot)(0, 0xffffffff);
    v30 = (v4 + 0x7b8);
    v34 = 0;
    for (; v34 < 0x100; v34 = (v34 + 1), v30 = (v30 + 44)) {
        if (*(f32 *)v30 <= 0.0f) continue;
        v50.w = 0xffffffff;
        v50.sb[3] = ((s32)((*(f32 *)v30 * 255.0f) * M(f32, v4, 0x20)));
        njSetQuadTexture(0, v50.w);
        v80 = (((f32)(syRand())) / 32768.0f);
        v60[0] = (((v80 * v80) + 0.5f) * M(f32, v30, 0x8));
        v80 = (((f32)(syRand())) / 32768.0f);
        v60[1] = (((v80 * v80) + 0.5f) * M(f32, v30, 0x8));
        *(s32 *)&v60[2] = M(s32, v30, 0xc);
        *(s32 *)&v60[3] = 0;
        BtlSpriteDraw3d(((u8 *)v60), gFxMod167Sprite, M(f32, v30, 0x14), M(f32, v30, 0x18), M(f32, v30, 0x1c), 0.0f);
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
