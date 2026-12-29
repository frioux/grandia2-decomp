#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_01029800[];

void BtlMod102Move68Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x34) > 0) {
        v8 = (v4 + 52);
        M(f32, v8, 0x38) = M(f32, v8, 0x8);
        M(f32, v8, 0x3c) = M(f32, v8, 0xc);
        M(f32, v8, 0x40) = M(f32, v8, 0x10);
        M(s32, v8, 0x48) = M(s32, v8, 0x20);
        njCnkEasyDrawObject((v8 + 48));
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    njSetTexture((v4 + 8));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    vC = ((M(s32, a0, 0x118)) + 152);
    v8 = 0;
    for (; v8 < 64; v8 = (v8 + 1), vC = (vC + 36)) {
        if (M(f32, vC, 0x4) <= 0.0f) continue;
        v10.w = 0xffffffff;
        v10.sb[3] = ((s32)(M(f32, vC, 0x4) * 255.0f));
        njSetQuadTexture(M(s32, vC, 0x20), v10.w);
        v20[0] = v20[1] = M(f32, vC, 0x8);
        *(s32 *)&v20[2] = 0;
        *(s32 *)&v20[3] = 0;
        BtlSpriteDraw3d(((u8 *)v20), D_01029800, M(f32, vC, 0xc), M(f32, vC, 0x10), M(f32, vC, 0x14), 0.0f);
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
