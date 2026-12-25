#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01440BE0(s32 a0) {
    M(f32, a0, 0x18) = (M(f32, a0, 0x18) + 4.0f);
    M(s32, a0, 0x4)++;
    if (M(s32, a0, 0x4) >= 32) {
        *(s32 *)a0 = 0;
    }
}
