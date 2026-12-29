#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod19FSprite2[];
extern s32 __fixunssfsi_m19F(f32);

void BtlMod19FUnit6AttackOtherDraw(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    s32 v18;
    s32 v1C;
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    s32 v30;
    v4 = M(s32, a0, 0x118);
    if (((M(f32, a0, 0xc) <= 0.0f) || (M(f32, v4, 0x10) <= 0.0f))) {
    } else {
        njFogDisable();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njSetTexture(M(s32, a0, 0x24));
        njQuadTextureStart(1);
        njSetQuadTexture(0, 0);
        v1C = 0;
        v18 = 0;
        v10 = v14 = 1.0f;
        njSetQuadTexture(0, (((__fixunssfsi_m19F((((M(f32, a0, 0xc) * 4.27819e+09f) * M(f32, v4, 0x10)) * (((((f32)(syRand())) / 32768.0f) * 0.3f) + 0.7f)))) & (-0x1000000)) + 0xffffff));
        switch (*(s32 *)(M(s32, a0, 0x11c))) {
        case 5:
            v30 = UnitPartPosition(*(s32 *)a0, 30);
            break;
        case 6:
            v30 = UnitPartPosition(*(s32 *)a0, 40);
            break;
        case 7:
            v30 = UnitPartPosition(*(s32 *)a0, 35);
            break;
        }
        BtlSpriteDraw3d(((u8 *)&v10), gFxMod19FSprite2, *(f32 *)v30, M(f32, v30, 0x4), M(f32, v30, 0x8), 0.0f);
        njQuadTextureEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njFogEnable();
    }
}
