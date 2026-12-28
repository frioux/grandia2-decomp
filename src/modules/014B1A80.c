#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A44[];

s32 func_014B1A80(s32 a0, s32 a1, s32 a2) {
    f32 vC;
    switch (*((s32 *) a0)) {
        case 0:
            if (a1 < M(s32, a0, 0x4))
            break;
            M(s32, a0, 0x4) = 0;
            (*((s32 *) a0))++;
        case 1:
            if (M(s32, a0, 0x4) < ((s32) M(f32, a0, 0x28))) {
            vC = ((*((f32 (**)(s32)) D_00100A44))((s32) ((((f32) M(s32, a0, 0x4)) / M(f32, a0, 0x28)) * 32767.0f)) * 0.5f) + 0.75f;
            vC = vC * (M(f32, a0, 0x14) * 3.0f);
            M(f32, a0, 0x8) = M(f32, a0, 0x8) + vC;
            M(f32, a0, 0xc) = M(f32, a0, 0xc) + (M(f32, a0, 0x18) * vC);
            M(s32, a0, 0x10) = M(s32, a0, 0x10) + ((a2 * M(s32, a0, 0x1c)) >> 8);
            M(s32, a0, 0x4)++;
        } else {
            (*((s32 *) a0))++;
            return 1;
        }
            break;
    }
    return 0;
}
