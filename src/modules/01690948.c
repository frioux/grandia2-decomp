#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01690948(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    vC = 1;
    while (!(vC > a1)) {
        vC = ((vC * 3) + 1);
    }
    while (vC > 0) {
        v8 = vC;
        while (v8 < a1) {
            v14 = M(s32, ((v8 * 32) + a0), 0x1c);
            v10 = (v8 - vC);
            while (v10 >= 0) {
                if (M(f32, v14, 0x4) < M(f32, M(s32, ((v10 * 32) + a0), 0x1c), 0x4)) {
                    M(s32, (((v10 + vC) * 32) + a0), 0x1c) = M(s32, ((v10 * 32) + a0), 0x1c);
                } else {
                    break;
                }
                v10 = (v10 - vC);
            }
            M(s32, (((v10 + vC) * 32) + a0), 0x1c) = v14;
            v8 = (v8 + 1);
        }
        vC = (vC / 3);
    }
}
