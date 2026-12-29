#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod193Sprite2[];
extern s32 __fixunssfsi_m193(f32);

void BtlMod193Unit4Attack1Draw(s32 a0) {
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
    njSetTexture(M(s32, v4, 0x8));
    DrawViewSet(1);
    vC = (v4 + 244);
    v8 = 0;
    for (; v8 < 10; v8 = (v8 + 1), vC = (vC + 16)) {
        if (*(s32 *)vC <= 0) continue;
        M(s32, M(s32, v4, 0xc), 0x18) = M(s32, vC, 0x8);
        njCnkEasyDrawMotion(M(s32, v4, 0xc), M(s32, v4, 0x10), M(f32, vC, 0xc));
    }
    DrawViewSet(0);
    njSetTexture((v4 + 20));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    v8 = ((M(s32, a0, 0x118)) + 0x194);
    v18 = 0;
    v1C = 0;
    v10 = v14 = M(f32, v4, 0xe8);
    vC = 0;
    for (; vC < 64; vC = (vC + 1), v8 = (v8 + 24)) {
        if (*(s32 *)v8 <= 0) continue;
        njSetQuadTexture(M(s32, v8, 0x8), (((__fixunssfsi_m193(((M(f32, v8, 0x4) * 4.27819e+09f) * M(f32, v4, 0xec)))) & (-0x1000000)) + 0xffffff));
        BtlSpriteDraw3d(((u8 *)&v10), gFxMod193Sprite2, M(f32, v8, 0xc), M(f32, v8, 0x10), M(f32, v8, 0x14), 0.0f);
    }
    njQuadTextureEnd();
}
