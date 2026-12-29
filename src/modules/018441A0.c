#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


s32 func_018441A0(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    v10 = ((((s32)((((double)(atan2f((*(f32 *)a1 - *(f32 *)a2), (M(f32, a1, 0x8) - M(f32, a2, 0x8))))) * 65536.0) / 6.283184)) - (M(s32, a0, 0x3c))) & 0xffff);
    if (((v10 < a3) || ((0x10000 - a3) < v10))) {
        M(s32, a0, 0x3c) = ((M(s32, a0, 0x3c)) - v10);
        return 1;
    }
    if (0x7fff >= v10) {
        M(s32, a0, 0x3c) = ((M(s32, a0, 0x3c)) + a3);
    } else {
        M(s32, a0, 0x3c) = ((M(s32, a0, 0x3c)) - a3);
    }
    return 0;
}
