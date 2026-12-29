#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlLightPtr[];
extern u8 D_010599B0[];

void BtlMod105Move79Draw(s32 a0) {
    s32 v4;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v8;
    s32 vC;
    f32 v10[4];
    f32 v20[4];
    s32 v30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    f32 v40[4];
    f32 v50[4];
    f32 v60[4];
    s32 pad70;
    s32 pad74;
    s32 pad78;
    s32 pad7C;
    f32 v80;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x24) > 0) {
        v8.w = (v4 + 36);
        if (M(f32, v8.w, 0x8) <= 0.0f) return;
        njSetTexture(M(s32, v4, 0x1c));
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        vC = *(s32 *)btlLightPtr;
        njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
        njCnkSetEasyLightIntensity(((M(f32, vC, 0x10) * *(f32 *)vC) / M(f32, M(s32, v4, 0x20), 0x20)), M(f32, vC, 0x8));
        njCalcVector(0, ((*(s32 *)btlLightPtr) + 60), ((u8 *)v10));
        njCnkSetEasyLight(v10[0], v10[1], v10[2]);
        v20[0] = (M(f32, v8.w, 0x8) - 1.0f);
        v20[1] = v20[2] = v20[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v20));
        M(f32, M(s32, v4, 0x20), 0x8) = M(f32, v8.w, 0x10);
        M(f32, M(s32, v4, 0x20), 0xc) = (M(f32, v8.w, 0x14) + M(f32, v8.w, 0x34));
        M(f32, M(s32, v4, 0x20), 0x10) = M(f32, v8.w, 0x18);
        M(s32, M(s32, v4, 0x20), 0x14) = M(s32, v8.w, 0x40);
        M(s32, M(s32, v4, 0x20), 0x18) = M(s32, v8.w, 0x38);
        M(f32, M(s32, v4, 0x20), 0x20) = M(f32, M(s32, v4, 0x20), 0x24) = M(f32, M(s32, v4, 0x20), 0x28) = M(f32, v8.w, 0xc);
        M(s32, M(s32, M(s32, v4, 0x20), 0x2c), 0x14) = M(s32, v8.w, 0x3c);
        njCnkEasyDrawObject(M(s32, v4, 0x20));
        v30 = (v8.w + 68);
        vC = 4;
        while (vC > 0) {
            v40[0] = (((M(f32, v8.w, 0x8) * 0.5f) * (((f32)vC) / 4.0f)) - 1.0f);
            v40[1] = v40[2] = v40[3] = 0.0f;
            njSetConstantMaterial(((u8 *)v40));
            M(f32, M(s32, v4, 0x20), 0x8) = *(f32 *)v30;
            M(f32, M(s32, v4, 0x20), 0xc) = (M(f32, v30, 0x4) + M(f32, v30, 0xc));
            M(f32, M(s32, v4, 0x20), 0x10) = M(f32, v30, 0x8);
            M(s32, M(s32, v4, 0x20), 0x14) = M(s32, v30, 0x18);
            M(s32, M(s32, v4, 0x20), 0x18) = M(s32, v30, 0x10);
            M(f32, M(s32, v4, 0x20), 0x20) = M(f32, M(s32, v4, 0x20), 0x24) = M(f32, M(s32, v4, 0x20), 0x28) = M(f32, v30, 0x1c);
            M(s32, M(s32, M(s32, v4, 0x20), 0x2c), 0x14) = M(s32, v30, 0x14);
            njCnkEasyDrawObject(M(s32, v4, 0x20));
            vC = (vC - 1);
            v30 = (v30 + 32);
        }
        DrawViewSet(0);
        v50[0] = v50[1] = v50[2] = v50[3] = 1.0f;
        njSetConstantMaterial(((u8 *)v50));
        njControl3D(0x100);
    }
    njSetTexture((v4 + 8));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    v30 = (v4 + 232);
    v80 = 0.29411763f;
    v60[0] = v60[1] = 1.0f;
    *(s32 *)&v60[2] = 0;
    *(s32 *)&v60[3] = 4;
    vC = 0;
    for (; vC < 12; vC = (vC + 1), v30 = (v30 + 40)) {
        if (*(f32 *)v30 <= 0.0f) continue;
        v8.w = 0xffffffff;
        v8.sb[3] = ((s32)(*(f32 *)v30 * 255.0f));
        njSetQuadTexture(0, v8.w);
        BtlSpriteDraw3d(((u8 *)v60), D_010599B0, M(f32, v30, 0x4), M(f32, v30, 0x8), M(f32, v30, 0xc), v80);
    }
    njQuadTextureEnd();
}
