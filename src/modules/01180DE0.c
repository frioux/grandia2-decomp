#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_01180DE0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 24);
    M(f32, v4, 0x14) = (M(f32, v4, 0x14) + -1.0f);
    *(f32 *)v4 = (*(f32 *)v4 + M(f32, v4, 0x10));
    M(f32, v4, 0x4) = (M(f32, v4, 0x4) + M(f32, v4, 0x14));
    M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x18));
    if (M(f32, v4, 0x4) <= 3e+01f) {
        M(f32, v4, 0x4) = (6e+01f - M(f32, v4, 0x4));
        M(f32, v4, 0x10) = (M(f32, v4, 0x10) * 0.5f);
        M(f32, v4, 0x14) = (M(f32, v4, 0x14) * -0.5f);
        M(f32, v4, 0x18) = (M(f32, v4, 0x18) * 0.5f);
    }
    if (1.0f <= M(f32, v4, 0x1c)) {
        v8 = ((*(s32 *)btlUnitsPtr) + ((M(s32, a0, 0x58)) * 0x254));
        if ((njSqrt((((*(f32 *)v4 - M(f32, v8, 0x80)) * (*(f32 *)v4 - M(f32, v8, 0x80))) + ((M(f32, v4, 0x8) - M(f32, v8, 0x88)) * (M(f32, v4, 0x8) - M(f32, v8, 0x88))))) < M(f32, v8, 0x70))) {
            func_0011CE28(a0, v8, ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88))))) * 65536.0) / 6.283184)));
            M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) - 0.025f);
            M(f32, v4, 0x10) = (M(f32, v4, 0x10) * -0.5f);
            M(f32, v4, 0x18) = (M(f32, v4, 0x18) * -0.5f);
        }
        M(s32, v4, 0xc) = (((M(s32, v4, 0xc)) + 0x1000) & 0xffff);
    } else {
        M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) - 0.025f);
        if (M(f32, v4, 0x1c) <= 0.0f) {
            M(s32, v4, 0x1c) = 0;
        }
    }
}
