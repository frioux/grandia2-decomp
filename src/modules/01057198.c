#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_01059AA0[];

void BtlMod105Move82Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    union { s32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture((v4 + 12));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    vC = ((M(s32, a0, 0x118)) + 0x110);
    v8 = 0;
    for (; v8 < 128; v8 = (v8 + 1), vC = (vC + 28)) {
        if (*(f32 *)vC <= 0.0f) continue;
        v10.b[2] = ((((f32)syRand()) / 32768.0f) < 0.5f ? 255 : 0);
        v10.b[1] = ((((f32)syRand()) / 32768.0f) < 0.5f ? 255 : 0);
        v10.b[0] = ((((f32)syRand()) / 32768.0f) < 0.5f ? 255 : 0);
        v10.sb[3] = ((s32)((*(f32 *)vC * 255.0f) * M(f32, v4, 0x2c)));
        njSetQuadTexture(0, v10.w);
        v20[0] = v20[1] = M(f32, vC, 0x14);
        *(s32 *)&v20[2] = M(s32, vC, 0x18);
        *(s32 *)&v20[3] = 0;
        BtlSpriteDraw3d(((u8 *)v20), D_01059AA0, M(f32, vC, 0x4), M(f32, vC, 0x8), M(f32, vC, 0xc), 0.0f);
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
