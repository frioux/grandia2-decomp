#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod18CSprite[];
extern s32 __fixunssfsi_m18C(f32);

void BtlMod18CUnit4Attack1Draw(s32 a0) {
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
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture((v4 + 8));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    vC = ((M(s32, a0, 0x118)) + 0x194);
    v18 = 0;
    v1C = 0;
    v8 = 0;
    for (; v8 < 128; v8 = (v8 + 1), vC = (vC + 44)) {
        if (*(s32 *)vC <= 0) continue;
        v10 = v14 = M(f32, vC, 0x8);
        njSetQuadTexture(M(s32, vC, 0xc), (((__fixunssfsi_m18C((M(f32, vC, 0x4) * 4.27819e+09f))) & (-0x1000000)) + 0xffffff));
        BtlSpriteDraw3d(((u8 *)&v10), gFxMod18CSprite, M(f32, vC, 0x14), M(f32, vC, 0x18), M(f32, vC, 0x1c), 0.0f);
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
