#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_010842F0(s32 a0) {
    s32 v4;
    v4 = (a0 + 28);
    M(f32, v4, 0x4) = (M(f32, v4, 0x4) + 0.16666667f);
    M(s32, v4, 0x1c) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    SePlayHeld(0x3ad, (v4 + 16));
}
