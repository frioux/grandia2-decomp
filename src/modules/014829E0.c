#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108114[];

void func_014829E0(s32 a0, s32 a1) {
    M(s32, a1, 0x4)++;
    switch (M(s32, a1, 0x8)) {
    case 0:
        M(f32, a0, 0x58) = 4e+02f;
        M(f32, a0, 0x34) = M(f32, M(s32, a1, 0xc), 0x80);
        M(f32, a0, 0x38) = M(f32, (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)(M(s32, a1, 0xc)), 1), 0x4);
        M(f32, a0, 0x3c) = M(f32, M(s32, a1, 0xc), 0x88);
        M(s32, a0, 0x4c) = 0x3c00;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x7c00) & 0xffff);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
        break;
    case 1:
        M(s32, a0, 0x50) = ((M(s32, a0, 0x50)) + 17);
        break;
    }
}
