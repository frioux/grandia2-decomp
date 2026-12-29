#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod190Sprite[];

void BtlMod190Unit4Attack1Draw(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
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
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x24) > 0) {
        v8 = (v4 + 36);
        njFogDisable();
        njSetTexture(M(s32, v4, 0x8));
        vC = (M(f32, v8, 0x4) * 0.5f);
        njCnkSetGaMultiAmbient(vC, vC, vC);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0xc));
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njFogEnable();
    }
    if (M(s32, v4, 0x30) > 0) {
        v8 = (v4 + 48);
        vC = 0.29411763f;
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njSetTexture((v4 + 28));
        njQuadTextureStart(1);
        v10[0] = v10[1] = 1.0f;
        *(s32 *)&v10[3] = 4;
        *(s32 *)&v10[2] = 0;
        v30.w = 0xffffffff;
        v30.sb[3] = ((s32)(M(f32, v8, 0x4) * 255.0f));
        njSetQuadTexture(0, v30.w);
        v40[0] = 0;
        v40[1] = 162.0272f;
        v40[2] = -155.96f;
        *(s32 *)&v40[3] = 4;
        BtlUnitCalcModelPoints(a0, ((u8 *)v40), 1);
        BtlSpriteDraw3d(((u8 *)v10), gFxMod190Sprite, v40[0], v40[1], v40[2], vC);
        njQuadTextureEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njFogEnable();
    }
}
