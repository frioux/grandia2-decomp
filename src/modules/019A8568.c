#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod19ASprite[];
extern u8 gFxMod19ASprite2[];
extern s32 __fixunssfsi_m19A(f32);

void BtlMod19AUnit4Attack3Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    s32 v18;
    s32 v1C;
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    f32 v30;
    f32 v34;
    s32 v38;
    s32 v3C;
    s32 pad40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    f32 v50;
    f32 v54;
    f32 v58;
    f32 v5C;
    f32 v60;
    s32 v64;
    f32 v68;
    f32 v6C;
    f32 v70;
    f32 v74;
    f32 v78;
    s32 v7C;
    f32 v80;
    f32 v84;
    f32 v88;
    f32 v8C;
    f32 v90;
    s32 v94;
    f32 v98;
    f32 v9C;
    f32 vA0;
    f32 vA4;
    f32 vA8;
    s32 vAC;
    f32 vB0;
    v4 = M(s32, a0, 0x118);
    njSetTexture((v4 + 8));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    vC = ((M(s32, a0, 0x118)) + 0x1b8);
    v18 = 0;
    v1C = 0;
    v8 = 0;
    for (; v8 < 128; v8 = (v8 + 1), vC = (vC + 36)) {
        if (*(s32 *)vC < 0) continue;
        v10 = v14 = M(f32, vC, 0x8);
        (*(s32 (**)(s32, u32))njSetQuadTextureSlot)(*(s32 *)vC, 0xffffffff);
        BtlSpriteDraw3d(((u8 *)&v10), gFxMod19ASprite, M(f32, vC, 0xc), M(f32, vC, 0x10), M(f32, vC, 0x14), 0.0f);
    }
    v8 = ((M(s32, a0, 0x118)) + 0x1bb8);
    v38 = 0;
    v3C = 0;
    (*(s32 (**)(s32, u32))njSetQuadTextureSlot)(33, 0xffffffff);
    vC = 0;
    for (; vC < 0x100; vC = (vC + 1), v8 = (v8 + 28)) {
        if (*(f32 *)v8 <= 0.0f) continue;
        v30 = v34 = *(f32 *)v8;
        BtlSpriteDraw3d(((u8 *)&v30), gFxMod19ASprite2, M(f32, v8, 0x4), M(f32, v8, 0x8), M(f32, v8, 0xc), 0.0f);
    }
    njQuadTextureEnd();
    vC = (v4 + 0x13b8);
    njSetTextureNum(32);
    njDrawTexture3DExStart(1);
    v5C = v8C = v60 = v78 = 0.0f;
    v74 = vA4 = v90 = vA8 = 1.0f;
    v54 = v6C = v84 = v9C = 0.05f;
    v8 = 0;
    for (; v8 < 128; v8 = (v8 + 1), vC = (vC + 16)) {
        if (*(f32 *)vC <= 0.0f) continue;
        v64 = v7C = v94 = vAC = (((__fixunssfsi_m19A((*(f32 *)vC * 4.27819e+09f))) & (-0x1000000)) + 0xffffff);
        vB0 = (M(f32, vC, 0x4) * 1.5e+02f);
        v50 = v80 = (M(f32, vC, 0x8) - vB0);
        v58 = v70 = (M(f32, vC, 0xc) - vB0);
        v68 = v98 = (M(f32, vC, 0x8) + vB0);
        v88 = vA0 = (M(f32, vC, 0xc) + vB0);
        njDrawTexture3DExSetData(((u8 *)&v50), 4);
    }
    njDrawTexture3DExEnd();
}
