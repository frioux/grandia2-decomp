#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_01045FB8[];

void BtlMod103Move166Draw(s32 a0) {
    s32 v4;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v8;
    s32 vC;
    f32 v10[4];
    f32 v20;
    s32 v24;
    f32 v28;
    f32 v2C;
    f32 v30;
    f32 v34;
    f32 v38;
    s32 v3C;
    f32 v40;
    f32 v44;
    f32 v48;
    f32 v4C;
    f32 v50;
    s32 v54;
    f32 v58;
    f32 v5C;
    f32 v60;
    f32 v64;
    f32 v68;
    s32 v6C;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v70;
    s32 pad74;
    s32 pad78;
    s32 pad7C;
    f32 v80[4];
    s32 pad90;
    s32 pad94;
    s32 pad98;
    s32 pad9C;
    v4 = M(s32, a0, 0x118);
    njSetTexture((v4 + 12));
    njSetTextureNum(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    vC = (v4 + 44);
    v10[3] = v20 = v34 = v50 = 0.0f;
    v64 = v68 = v38 = v4C = 1.0f;
    v10[0] = v28 = -128.0f;
    v10[1] = v44 = -128.0f;
    v58 = v40 = 128.0f;
    v5C = v2C = 128.0f;
    v10[2] = v30 = v48 = v60 = 0.0f;
    v8.w = 0;
    while ((s32)v8.w < 4) {
        if ((*(f32 *)vC <= 0.0f) || (M(f32, vC, 0x4) <= 0.0f)) {
        } else {
            njPushMatrixEx();
            njTranslate(0, M(f32, vC, 0x8), M(f32, vC, 0xc), M(f32, vC, 0x10));
            njRotateXYZ(0, M(s32, vC, 0x14), M(s32, vC, 0x18), M(s32, vC, 0x1c));
            njScale(0, M(f32, vC, 0x4), M(f32, vC, 0x4), M(f32, vC, 0x4));
            v70.w = 0xffffffff;
            v70.sb[3] = ((s32)(*(f32 *)vC * 128.0f));
            v24 = v3C = v54 = v6C = v70.w;
            njDrawTexture3D(((u8 *)v10), 4, 1);
            njPopMatrixEx();
        }
        v8.w = (v8.w + 1);
        vC = (vC + 32);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
    njQuadTextureStart(1);
    njSetQuadTexture(1, 0);
    vC = (v4 + 172);
    v70.w = 0;
    for (; (s32)v70.w < 4; v70.w = (v70.w + 1), vC = (vC + 40)) {
        if (*(f32 *)vC <= 0.0f) continue;
        v8.w = 0xffffffff;
        v8.sb[3] = ((s32)(*(f32 *)vC * 192.0f));
        njSetQuadTexture(1, v8.w);
        v80[0] = (M(f32, vC, 0x8) * M(f32, vC, 0x4));
        v80[1] = (M(f32, vC, 0xc) * M(f32, vC, 0x4));
        *(s32 *)&v80[2] = 0;
        *(s32 *)&v80[3] = M(s32, vC, 0x24);
        if ((M(s32, vC, 0x24)) & 1) {
            M(f32, ((u8 *)&((struct { u8 b[32]; } *)D_01045FB8)[M(s32, vC, 0x20)]), 0x8) = 128.0f;
            BtlSpriteDraw3d(((u8 *)v80), ((u8 *)&((struct { u8 b[32]; } *)D_01045FB8)[M(s32, vC, 0x20)]), M(f32, vC, 0x10), 0.0f, M(f32, vC, 0x14), 0.0f);
            M(s32, ((u8 *)&((struct { u8 b[32]; } *)D_01045FB8)[M(s32, vC, 0x20)]), 0x8) = 0;
        } else {
            BtlSpriteDraw3d(((u8 *)v80), ((u8 *)&((struct { u8 b[32]; } *)D_01045FB8)[M(s32, vC, 0x20)]), M(f32, vC, 0x10), 0.0f, M(f32, vC, 0x14), 0.0f);
        }
    }
    njQuadTextureEnd();
    DrawViewSet(1);
    v70.w = ((M(s32, a0, 0x118)) + 0x14c);
    vC = 0;
    for (; vC < 64; vC = (vC + 1), v70.w = (v70.w + 56)) {
        if (*(f32 *)v70.w <= 0.0f) continue;
        M(f32, M(s32, v4, 0x8), 0x8) = M(f32, v70.w, 0x10);
        M(f32, M(s32, v4, 0x8), 0xc) = M(f32, v70.w, 0x14);
        M(f32, M(s32, v4, 0x8), 0x10) = M(f32, v70.w, 0x18);
        M(s32, M(s32, v4, 0x8), 0x14) = M(s32, v70.w, 0x20);
        M(s32, M(s32, v4, 0x8), 0x18) = M(s32, v70.w, 0x24);
        M(s32, M(s32, v4, 0x8), 0x1c) = M(s32, v70.w, 0x28);
        M(f32, M(s32, v4, 0x8), 0x20) = (M(f32, v70.w, 0x4) * *(f32 *)v70.w);
        M(f32, M(s32, v4, 0x8), 0x24) = (M(f32, v70.w, 0x4) * *(f32 *)v70.w);
        M(f32, M(s32, v4, 0x8), 0x28) = (M(f32, v70.w, 0x4) * *(f32 *)v70.w);
        njCnkEasyDrawObject(M(s32, v4, 0x8));
    }
    DrawViewSet(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
