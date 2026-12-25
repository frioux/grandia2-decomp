#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010190C[];
extern u8 D_001082F8[];

void func_01940708(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)) + 128);
        M(s32, a0, 0x50) = ((((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)(*(f32 *)v8, M(f32, v8, 0x8)))) * 65536.0) / 6.283184)) + 0x9100) & 0xffff);
    }
}
