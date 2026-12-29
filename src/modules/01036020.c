#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_01045E20[];

void BtlMod103Move73Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v40;
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture((v4 + 8));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    vC = ((M(s32, a0, 0x118)) + 40);
    v10 = 0.29411763f;
    v20[0] = v20[1] = 1.0f;
    *(s32 *)&v20[3] = 4;
    *(s32 *)&v20[2] = 0;
    v8 = 0;
    for (; v8 < 128; v8 = (v8 + 1), vC = (vC + 28)) {
        if (*(f32 *)vC <= 0.0f) continue;
        v40.w = 0xffffffff;
        v40.sb[3] = ((s32)(*(f32 *)vC * 255.0f));
        njSetQuadTexture(0, v40.w);
        BtlSpriteDraw3d(((u8 *)v20), D_01045E20, M(f32, vC, 0x4), M(f32, vC, 0x8), M(f32, vC, 0xc), v10);
    }
    if (0.0f < M(f32, v4, 0x20)) {
        v20[0] = v20[1] = ((njSin(((s32)(M(f32, v4, 0x20) * 16384.0f))) * 3.0f) + 3.0f);
        v40.w = 0xffd0ffff;
        v40.sb[3] = ((s32)(M(f32, v4, 0x20) * 255.0f));
        njSetQuadTexture(0, v40.w);
        v40.w = UnitPartPosition(*(s32 *)a0, 19);
        BtlSpriteDraw3d(((u8 *)v20), D_01045E20, *(f32 *)v40.w, M(f32, v40.w, 0x4), M(f32, v40.w, 0x8), v10);
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
