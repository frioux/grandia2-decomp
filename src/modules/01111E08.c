#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_011141B0[];

void BtlMod111Draw(s32 a0) {
    s32 pad4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    s32 v30;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v34;
    s32 v38;
    if (M(f32, a0, 0xc) <= 0.0f) return;
    njSetTexture(((M(s32, M(s32, a0, 0x120), 0x24)) + 12));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    v30 = M(s32, a0, 0x11c);
    v10[0] = v10[1] = 1.5f;
    *(s32 *)&v10[2] = 0;
    *(s32 *)&v10[3] = 0;
    if (!((*(s32 *)v30 <= 0) || !(0.0f < M(f32, v30, 0x4)))) {
        v34.w = 0xffffffff;
        v34.sb[3] = ((s32)((M(f32, v30, 0x4) * 255.0f) * M(f32, a0, 0xc)));
        njSetQuadTexture(0, v34.w);
        BtlSpriteDraw3d(((u8 *)v10), D_011141B0, M(f32, v30, 0xc), M(f32, v30, 0x10), M(f32, v30, 0x14), 0.0f);
        v38 = ((M(s32, a0, 0x11c)) + 56);
        v34.w = 0;
        for (; ((s32)v34.w < 16); v34.w = (v34.w + 1), v38 = (v38 + 32)) {
            if (*(s32 *)v38 <= 0) continue;
            v10[0] = v10[1] = M(f32, v38, 0x4);
            BtlSpriteDraw3d(((u8 *)v10), D_011141B0, M(f32, v38, 0x8), M(f32, v38, 0xc), M(f32, v38, 0x10), 0.0f);
        }
    }
    njQuadTextureEnd();
}
