#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_013D4DA0(s32, s32);

void func_013D4B50(s32 a0, s32 a1) {
    if (M(f32, a1, 0x6c) < (((f32)((u32)(M(s32, M(s32, a1, 0xc), 0x4)))) - 1.0f)) {
        M(f32, a1, 0x6c) = (M(f32, a1, 0x6c) + 0.5f);
    }
    M(f32, a1, 0x4d0) = (M(f32, a1, 0x4d0) - 0.008333334f);
    if (((((f32)(syRand())) / 32768.0f) < 0.083333336f)) {
        M(f32, a1, 0x4e8) = (((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f);
        func_013D4DA0(a0, a1);
    }
    M(f32, a1, 0x4e8) = (M(f32, a1, 0x4e8) - 0.125f);
    if (!((!(M(f32, a1, 0x6c) >= (((f32)((u32)(M(s32, M(s32, a1, 0xc), 0x4)))) - 1.0f)) || !(M(f32, a1, 0x4e8) <= 0.0f)) || !(M(f32, a1, 0x4d0) < 0.0f))) {
        M(s32, a0, 0x50)++;
        M(s32, a0, 0x54) = 0;
    }
}
