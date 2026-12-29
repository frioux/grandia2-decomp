#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0106AEE0[];

void BtlMod106Move85Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    f32 v20[4];
    f32 v30[4];
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    f32 v50[4];
    s32 pad60;
    s32 pad64;
    s32 pad68;
    s32 pad6C;
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    njSetTexture(M(s32, v4, 0x20));
    if (M(s32, v4, 0x24) > 0) {
        v8 = (v4 + 36);
        njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
        njCnkSetEasyLightIntensity(0.0f, 1.0f);
        njCnkSetEasyLight(0.0f, -1.0f, 0.0f);
        M(f32, M(s32, v4, 0x1c), 0x8) = M(f32, v8, 0xc);
        M(f32, M(s32, v4, 0x1c), 0xc) = M(f32, v8, 0x10);
        M(f32, M(s32, v4, 0x1c), 0x10) = M(f32, v8, 0x14);
        M(s32, M(s32, v4, 0x1c), 0x1c) = ((s32)(njCos(((M(s32, v8, 0x8)) * 0x200)) * 5.12e+03f));
        M(f32, M(s32, M(s32, v4, 0x1c), 0x2c), 0x20) = M(f32, M(s32, M(s32, v4, 0x1c), 0x2c), 0x24) = M(f32, M(s32, M(s32, v4, 0x1c), 0x2c), 0x28) = M(f32, v8, 0x30);
        M(s32, M(s32, v4, 0x1c), 0x18) = ((M(s32, v8, 0x1c)) + (M(s32, v8, 0x20)));
        M(f32, M(s32, M(s32, v4, 0x1c), 0x2c), 0x8) = M(f32, v8, 0x24);
        njCnkEasyDrawObject(M(s32, v4, 0x1c));
        M(s32, M(s32, v4, 0x1c), 0x18) = ((M(s32, v8, 0x1c)) + (M(s32, v8, 0x28)));
        M(f32, M(s32, M(s32, v4, 0x1c), 0x2c), 0x8) = M(f32, v8, 0x2c);
        njCnkEasyDrawObject(M(s32, v4, 0x1c));
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        M(f32, M(s32, M(s32, v4, 0x1c), 0x2c), 0x8) = M(f32, v8, 0x24);
        vC = 1;
        while (vC < 4) {
            v10[0] = (-(((((f32)vC) / 4.0f) * 0.35f) + 0.6f));
            v10[1] = v10[2] = v10[3] = 0.0f;
            njSetConstantMaterial(((u8 *)v10));
            M(s32, M(s32, v4, 0x1c), 0x18) = (((M(s32, v8, 0x1c)) + (M(s32, v8, 0x20))) - (((vC * 0x300) + 0x1a00) * vC));
            njCnkEasyDrawObject(M(s32, v4, 0x1c));
            vC = (vC + 1);
        }
        M(f32, M(s32, M(s32, v4, 0x1c), 0x2c), 0x8) = M(f32, v8, 0x2c);
        vC = 1;
        while (vC < 8) {
            v20[0] = (-(((((f32)vC) / 8.0f) * 0.35f) + 0.6f));
            v20[1] = v20[2] = v20[3] = 0.0f;
            njSetConstantMaterial(((u8 *)v20));
            M(s32, M(s32, v4, 0x1c), 0x18) = (((M(s32, v8, 0x1c)) + (M(s32, v8, 0x28))) - (((vC * 0x180) + 0xd00) * vC));
            njCnkEasyDrawObject(M(s32, v4, 0x1c));
            vC = (vC + 1);
        }
        v30[0] = v30[1] = v30[2] = v30[3] = 1.0f;
        njSetConstantMaterial(((u8 *)v30));
        njControl3D(0x100);
        DrawViewSet(0);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture((v4 + 8));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    v8 = ((M(s32, a0, 0x118)) + 144);
    vC = 0;
    for (; vC < 64; vC = (vC + 1), v8 = (v8 + 32)) {
        if (*(f32 *)v8 <= 0.0f) continue;
        v40.w = 0xffffffff;
        v40.sb[3] = ((s32)(*(f32 *)v8 * 255.0f));
        njSetQuadTexture(0, v40.w);
        v50[0] = v50[1] = M(f32, v8, 0x4);
        *(s32 *)&v50[2] = M(s32, v8, 0x18);
        *(s32 *)&v50[3] = 0;
        BtlSpriteDraw3d(((u8 *)v50), D_0106AEE0, M(f32, v8, 0x8), M(f32, v8, 0xc), M(f32, v8, 0x10), 0.0f);
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
