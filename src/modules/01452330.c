#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001081E8[];

void func_01452330(s32 a0) {
    s32 v4;
    v4 = (a0 + 0x480);
    if (M(s32, v4, 0x8) < 48) {
        *(f32 *)v4 = (((f32)(48 - (M(s32, v4, 0x8)))) / 48.0f);
        *(f32 *)v4 = (*(f32 *)v4 * *(f32 *)v4);
    } else {
        M(f32, v4, 0x4) = *(f32 *)v4 = 0.0f;
        return;
    }
    M(f32, v4, 0x4) = (((1.0f - *(f32 *)v4) * 1.75f) + 0.25f);
    (*(s32 (**)(s32, s32, s32))D_001081E8)(M(s32, a0, 0xc), 4, -4);
    M(s32, v4, 0x8)++;
}
