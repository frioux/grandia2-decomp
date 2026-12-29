#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_014C26D8(s32 a0, s32 a1) {
    ModelPlistScrollUv(M(s32, M(s32, M(s32, a0, 0x8), 0x4), 0x4), ((s16)((M(u16, a1, 0xc)) - (M(u16, a0, 0x34)))), ((s16)((M(u16, a1, 0x10)) - (M(u16, a0, 0x38)))));
    M(s32, a0, 0x34) = M(s32, a1, 0xc);
    M(s32, a0, 0x38) = M(s32, a1, 0x10);
    ModelPlistScrollUv(M(s32, M(s32, M(s32, M(s32, a0, 0x8), 0x2c), 0x4), 0x4), ((s16)((M(u16, a1, 0x14)) - (M(u16, a0, 0x3c)))), ((s16)((M(u16, a1, 0x18)) - (M(u16, a0, 0x40)))));
    M(s32, a0, 0x3c) = M(s32, a1, 0x14);
    M(s32, a0, 0x40) = M(s32, a1, 0x18);
}
