#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01879748(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 0x1e8);
    v8 = 0;
    while (v8 < 32) {
        switch ((*(s32 *)v4 < -127)) {
        case 0:
            if (!((M(s32, v4, 0x4)) & 3)) {
                (*(s32 *)v4)++;
                if (*(s32 *)v4 >= 32) {
                    *(s32 *)v4 = -0x100;
                }
            }
            M(s32, v4, 0x4)++;
            if (*(s32 *)v4 < 0) break;
            M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x14));
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x18));
            M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x1c));
            M(f32, v4, 0x14) = (M(f32, v4, 0x14) * 0.97f);
            M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) * 0.97f);
            M(f32, v4, 0x18) = (M(f32, v4, 0x18) + 0.02f);
        }
        v8 = (v8 + 1);
        v4 = (v4 + 32);
    }
}
