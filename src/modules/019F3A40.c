#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod19FSprite[];
extern s32 __fixunssfsi_m19F(f32);

void BtlMod19FDrawPost(s32 a0) {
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
    if (M(f32, a0, 0xc) <= 0.0f) return;
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v4 = M(s32, a0, 0x120);
    njSetTexture(((M(s32, v4, 0x24)) + 12));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    v1C = 0;
    v18 = 0;
    v30 = ((M(s32, a0, 0x11c)) + 0x980);
    v4 = 0;
    for (; v4 < 64; v4 = (v4 + 1), v30 = (v30 + 28)) {
        if (*(f32 *)v30 <= 0.0f) continue;
        njSetQuadTexture(0, (((__fixunssfsi_m19F((M(f32, a0, 0xc) * 4.27819e+09f))) & (-0x1000000)) + 0xffffff));
        v10 = v14 = *(f32 *)v30;
        BtlSpriteDraw3d(((u8 *)&v10), gFxMod19FSprite, M(f32, v30, 0x4), M(f32, v30, 0x8), M(f32, v30, 0xc), 0.0f);
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
