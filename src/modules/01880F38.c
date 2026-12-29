#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod187Spawn2(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 208);
    v8 = 0;
    while (v8 < 32) {
        if (*(s32 *)v4 < -127) break;
        v8 = (v8 + 1);
        v4 = (v4 + 36);
    }
    if (v8 >= 32) return;
    M(s32, v4, 0x4) = 0;
    *(s32 *)v4 = 0;
    v8 = UnitPartPosition(4, (*(s32 *)(M(s32, a0, 0x11c)) == 5 ? 50 : 54));
    M(f32, v4, 0x8) = *(f32 *)v8;
    M(f32, v4, 0xc) = M(f32, v8, 0x4);
    M(f32, v4, 0x10) = M(f32, v8, 0x8);
    M(f32, v4, 0x14) = 1.0f;
    v8 = ((s32)((((double)(atan2f((M(f32, v4, 0x8) - M(f32, a0, 0x80)), (M(f32, v4, 0x10) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
    M(f32, v4, 0x18) = (njSin(v8) * 5.0f);
    M(f32, v4, 0x1c) = (njCos(v8) * 5.0f);
    M(f32, v4, 0x20) = 1.0f;
}
