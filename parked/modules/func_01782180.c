/* score 865: the disc keeps v0 free, so every temporary is one register up */
#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01782180(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x14);
    v8 = (v4 + 100);
    vC = 0;
    for (; vC < 2; vC = (vC + 1), v8 = (v8 + 36)) {
        if (*(s32 *)v8 <= 0) continue;
        M(s32, v8, 0x18) = ((M(s32, v8, 0x18)) - 64);
        M(s32, v8, 0x20) = ((M(s32, v8, 0x20)) + 32);
        M(s32, v8, 0x1c) = (vC & 1 ? ((M(s32, v8, 0x1c)) + 64) : ((M(s32, v8, 0x1c)) - 64));
        switch (*(s32 *)v8) {
        case 1:
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.00625f);
            if (1.0f < M(f32, v8, 0x4)) {
                M(f32, v8, 0x4) = 1.0f;
            }
            break;
        case 2:
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) - 0.0078125f);
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.0078125f);
            if (M(f32, v8, 0x4) <= 0.0f) {
                *(s32 *)v8 = 0;
            }
            break;
        }
    }
}
