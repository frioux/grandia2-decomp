#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod105Spawn2(s32 a0, f32 a1, f32 a2, f32 a3) {
    s32 v10;
    s32 v14;
    v10 = ((M(s32, a0, 0x118)) + 0x110);
    v14 = 0;
    while (v14 < 128) {
        if (*(f32 *)v10 <= 0.0f) break;
        v14 = (v14 + 1);
        v10 = (v10 + 28);
    }
    if (v14 >= 128) return;
    *(f32 *)v10 = 1.0f;
    M(f32, v10, 0x14) = (((((f32)(syRand())) / 32768.0f) * 0.4f) + 0.6f);
    M(s32, v10, 0x10) = 0;
    M(s32, v10, 0x18) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(f32, v10, 0x4) = a1;
    M(f32, v10, 0x8) = a2;
    M(f32, v10, 0xc) = a3;
}
