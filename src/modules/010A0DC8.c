#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_010A2BD0[];

void func_010A0DC8(s32 a0) {
    union {
        s32 w;
        u8 b[4];
        s8 sb[4];
        u16 h[2];
        s16 sh[2];
    } v4;
    s32 v8;
    s32 padC;
    f32 v10[4];
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    s32 v30;
    if (M(f32, a0, 0xc) <= 0.0f)
        return;
    v8 = M(s32, a0, 0x120);
    njSetTexture(M(s32, v8, 0x24) + 12);
    if ((*((s32 *) v8)) == 52) {
        njFogDisable();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        v4.w = 0xffffff;
    } else {
        v4.w = 0x6010;
    }
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    *((s32 *) (&v10[3])) = 0;
    v30 = M(s32, a0, 0x11c) + 4;
    v8 = 0;
    for (; v8 < 12; v8 = v8 + 1, v30 = v30 + 36) {
        if ((*((f32 *) v30)) <= 0.0f)
            continue;
        v4.sb[3] = (s32) (((*((f32 *) v30)) * 255.0f) * M(f32, a0, 0xc));
        njSetQuadTexture(0, v4.w);
        v10[0] = (v10[1] = M(f32, v30, 0x4));
        *((s32 *) (&v10[2])) = M(s32, v30, 0x20);
        BtlSpriteDraw3d((u8 *) v10, D_010A2BD0, M(f32, v30, 0x8), M(f32, v30, 0xc) + (M(f32, v30, 0x4) * 104.0f), M(f32, v30, 0x10), 0.0f);
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
