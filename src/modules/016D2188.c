#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod16DSprite3[];

void func_016D2188(s32 a0) {
    s32 v4;
    s32 v8;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } vC;
    f32 v10[4];
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    v8 = (a0 + 0x1580);
    v4 = 0;
    for (; v4 < 0x210; v4 = (v4 + 1), v8 = (v8 + 32)) {
        if (*(f32 *)v8 <= 0.0f) continue;
        vC.w = 0xffffffff;
        vC.sb[3] = ((s32)((*(f32 *)v8 * 255.0f) * (((f32)(syRand())) / 32768.0f)));
        njSetQuadTexture(0, vC.w);
        v10[0] = ((((f32)(syRand())) / 32768.0f) + 2.0f);
        v10[1] = ((((f32)(syRand())) / 32768.0f) + 2.0f);
        *(s32 *)&v10[2] = ((s32)(-(((((f32)(syRand())) / 32768.0f) * 1024.0f) + 3584.0f)));
        *(s32 *)&v10[3] = 0;
        BtlSpriteDraw3d(((u8 *)v10), gFxMod16DSprite3, (M(f32, v8, 0x8) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 1e+01f)), (M(f32, v8, 0xc) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 1e+01f)), (M(f32, v8, 0x10) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 1e+01f)), 0.0f);
    }
}
