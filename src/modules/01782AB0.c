#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01782AB0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x14);
    v8 = (v4 + 172);
    vC = 0;
    while (vC < 8) {
        if (*(s32 *)v8 <= 0) goto L97;
        switch (*(s32 *)v8) {
        case 1:
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.03125f);
            if (1.0f <= M(f32, v8, 0x8)) {
                M(f32, v8, 0x8) = 1.0f;
                (*(s32 *)v8)++;
            }
            break;
        case 2:
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) - 0.015625f);
            if (M(f32, v8, 0x8) <= 0.0f) {
                *(s32 *)v8 = 0;
            }
            break;
        }
        M(f32, v8, 0x18) = (M(f32, v8, 0x18) + 5.0f);
        M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) + 25.0f);
        M(s32, v8, 0x4)++;
        L97:;
        vC = (vC + 1);
        v8 = (v8 + 44);
    }
}
