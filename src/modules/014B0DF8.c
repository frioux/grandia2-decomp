#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_014B0DF8(s32 a0, s32 a1, s32 a2) {
    ModelTreeScrollUv(M(s32, a0, 0x4), ((s16)((*(u16 *)&a1) - (M(u16, a0, 0xc)))), ((s16)((*(u16 *)&a2) - (M(u16, a0, 0x10)))));
    M(s32, a0, 0xc) = a1;
    M(s32, a0, 0x10) = a2;
}
