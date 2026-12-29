#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod15EEffect[];

void FxMod15EMovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)gFxMod15EEffect;
    v14 = M(s32, v10, 0x14);
    if (a1 < 21) {
        if (a1 >= 11) {
            movSetVertexColor(a0, 0, (((f32)(a1 - 10)) / 1e+01f), 1.0f, 1.0f, 1.0f);
            movSetVertexColor(a0, 1, (((f32)(a1 - 10)) / 1e+01f), 1.0f, 1.0f, 1.0f);
            movSetVertexColor(a0, 2, (((f32)(a1 - 10)) / 1e+01f), 1.0f, 1.0f, 1.0f);
            movSetVertexColor(a0, 3, (((f32)(a1 - 10)) / 1e+01f), 1.0f, 1.0f, 1.0f);
        }
    } else if (a1 == 101) {
        M(s32, v14, 0x1c)++;
    } else if (a1 == 162) {
        M(s32, v14, 0x1c)++;
    } else if (a1 == 200) {
        BtlUnitHitAreaTargets(M(s32, v10, 0x18), 0);
        BtlCamShakeStart(50, 15.0f, 0.0f, 5.0f, 0.0f, 1);
        BtlCamShakeSetMoviePos(-26.666687f, -2e+01f);
    }
    switch (a1) {
    case 54:
        SePlayHeld(0x1a3, 0);
        break;
    case 72:
        SePlayHeld(0x1a1, 0);
        break;
    case 100:
        SePlayHeld(0x1a8, 0);
        break;
    case 108:
        SePlayHeld(0x1a2, 0);
        break;
    case 122:
        SePlayHeld(0x1a9, 0);
        break;
    case 135:
        SePlayHeld(0x1a4, 0);
        break;
    case 143:
        SePlayHeld(0x1a3, 0);
        break;
    case 157:
        SePlayHeld(0x1a5, 0);
        break;
    case 163:
        SePlayHeld(0x1a6, 0);
        break;
    case 192:
        SePlayHeld(0x1a7, 0);
        break;
    case 202:
        SePlayHeld(0x1a8, 0);
        break;
    }
}
