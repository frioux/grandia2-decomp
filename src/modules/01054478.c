#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01054478(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 0x16c);
    v8 = 0;
    while (v8 < 0x100) {
        switch ((*(s32 *)v4 < -127)) {
        case 0:
            if (!((M(s32, v4, 0x4)) & 7)) {
                (*(s32 *)v4)++;
                if (*(s32 *)v4 >= 24) {
                    *(s32 *)v4 = -0x100;
                }
            }
            M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x14));
            M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x1c));
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x18));
            if (M(f32, v4, 0xc) < 2e+02f) {
                M(f32, v4, 0xc) = 2e+02f;
            } else {
                M(f32, v4, 0x18) = (M(f32, v4, 0x18) - 0.1f);
            }
            M(s32, v4, 0x4)++;
        }
        v8 = (v8 + 1);
        v4 = (v4 + 32);
    }
}
