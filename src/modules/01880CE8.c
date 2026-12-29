#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod187Sprite2[];
extern s32 __fixunssfsi_m187(f32);

void BtlMod187Unit5Attack1Draw(s32 a0) {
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
    if (*(s32 *)(M(s32, a0, 0x11c)) == 6) {
        njFogDisable();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
    }
    njSetTexture((v4 + 8));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    vC = ((M(s32, a0, 0x118)) + 208);
    v18 = 0;
    v1C = 0;
    v8 = 0;
    for (; v8 < 32; v8 = (v8 + 1), vC = (vC + 36)) {
        if (*(s32 *)vC < 0) continue;
        v10 = v14 = M(f32, vC, 0x14);
        njSetQuadTexture(*(s32 *)vC, (((__fixunssfsi_m187((M(f32, vC, 0x20) * 4.27819e+09f))) & (-0x1000000)) + 0xffffff));
        BtlSpriteDraw3d(((u8 *)&v10), gFxMod187Sprite2, M(f32, vC, 0x8), M(f32, vC, 0xc), M(f32, vC, 0x10), 0.0f);
    }
    njQuadTextureEnd();
    if (*(s32 *)(M(s32, a0, 0x11c)) == 5) {
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njFogEnable();
    }
}
