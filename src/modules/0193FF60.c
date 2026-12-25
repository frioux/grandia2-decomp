#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108190[];

void func_0193FF60(s32 a0) {
    s32 v4;
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa4) = 0;
            if (*(s32 *)a0 < 4) {
                v4 = M(s32, a0, 0x120);
                M(s32, a0, 0x28) = M(s32, v4, 0x58);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x90);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            } else {
                v4 = M(s32, a0, 0x120);
                M(s32, a0, 0x28) = M(s32, v4, 0x38);
                M(s32, a0, 0x2c) = M(s32, v4, 0x4c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x60);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(f32, a0, 0x10c) = 3e+01f;
            M(s32, a0, 0x54)++;
        case 1:
            if (__builtin_fabsf(M(f32, a0, 0x10c)) < 32.0f) {
                M(s32, a0, 0xa8) = ((s32)(((f32)(M(s32, a0, 0xa8))) + (__builtin_fabsf(M(f32, a0, 0x10c)) * 224.0f)));
            } else {
                M(s32, a0, 0xa8) = ((M(s32, a0, 0xa8)) + 0x1c00);
            }
            M(s32, a0, 0xa8) = ((M(s32, a0, 0xa8)) & 0xffff);
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 2, 0)) {
                M(s32, a0, 0x3c) = 0;
            }
            M(f32, a0, 0x84) = (M(f32, a0, 0x84) + M(f32, a0, 0x10c));
            M(f32, a0, 0x10c) = (M(f32, a0, 0x10c) - 0.5f);
            break;
        }
        break;
    }
}
