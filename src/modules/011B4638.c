#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlFlareTexListPtr[];
extern u8 D_011B6ED0[];

void BtlMod11BMove2Draw(s32 a0) {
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
    DrawViewSet(1);
    v8 = ((M(s32, a0, 0x118)) + 12);
    vC = 0;
    for (; vC < 32; vC = (vC + 1), v8 = (v8 + 64)) {
        if (*(f32 *)v8 <= 0.0f) continue;
        M(f32, M(s32, v4, 0x8), 0x8) = M(f32, v8, 0x10);
        M(f32, M(s32, v4, 0x8), 0xc) = M(f32, v8, 0x14);
        M(f32, M(s32, v4, 0x8), 0x10) = M(f32, v8, 0x18);
        M(s32, M(s32, v4, 0x8), 0x14) = M(s32, v8, 0x28);
        M(s32, M(s32, v4, 0x8), 0x18) = M(s32, v8, 0x2c);
        M(s32, M(s32, v4, 0x8), 0x1c) = M(s32, v8, 0x30);
        M(f32, M(s32, v4, 0x8), 0x20) = (M(f32, v8, 0x4) * *(f32 *)v8);
        M(f32, M(s32, v4, 0x8), 0x24) = (M(f32, v8, 0x4) * *(f32 *)v8);
        M(f32, M(s32, v4, 0x8), 0x28) = (M(f32, v8, 0x4) * *(f32 *)v8);
        njCnkEasyDrawObject(M(s32, v4, 0x8));
    }
    DrawViewSet(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njSetTexture(*(s32 *)btlFlareTexListPtr);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    v8 = (v4 + 0x80c);
    v10 = v14 = 1.0f;
    v18 = 0;
    v1C = 0;
    vC = 0;
    for (; vC < 24; vC = (vC + 1), v8 = (v8 + 28)) {
        if (*(s32 *)v8 < 0) continue;
        (*(s32 (**)(s32, u32))njSetQuadTextureSlot)(((((*(s32 *)v8) - 1) / 2) + 9), 0xffffffff);
        BtlSpriteDraw3d(((u8 *)&v10), D_011B6ED0, M(f32, v8, 0x4), M(f32, v8, 0x8), M(f32, v8, 0xc), 0.0f);
    }
    njQuadTextureEnd();
}
