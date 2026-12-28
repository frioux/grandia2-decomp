#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct {
    s32 w[3];
} Block12;
extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

s32 func_01591400(s32 a0, s32 a1, s32 a2) {
    s32 vC;
    f32 v10[4];
    f32 v20[4];
    s32 v30;
    s32 v34;
    s32 v38;
    v38 = 0;
    v34 = 0;
    v30 = 0;
    vC = *((s32 *) btlUnitsPtr);
    while (v30 < 12) {
        if ((*((u32 *) (*((s32 *) btlUnitMaskPtr)))) & (1 << v30)) {
            if (!v38) {
                *((Block12 *) ((u8 *) v20)) = M(Block12, vC, 128);
                *((Block12 *) ((u8 *) v10)) = *((Block12 *) ((u8 *) v20));
                v38 = 1;
            } else {
                if (M(f32, vC, 0x80) < v10[0]) {
                    v10[0] = M(f32, vC, 0x80);
                } else
                    if (M(f32, vC, 0x80) > v20[0]) {
                    v20[0] = M(f32, vC, 0x80);
                }
                if (M(f32, vC, 0x84) < v10[1]) {
                    v10[1] = M(f32, vC, 0x84);
                } else
                    if (M(f32, vC, 0x84) > v20[1]) {
                    v20[1] = M(f32, vC, 0x84);
                }
                if (M(f32, vC, 0x88) < v10[2]) {
                    v10[2] = M(f32, vC, 0x88);
                } else
                    if (M(f32, vC, 0x88) > v20[2]) {
                    v20[2] = M(f32, vC, 0x88);
                }
            }
            v34 = v34 + 1;
        }
        v30 = v30 + 1;
        vC = vC + 0x254;
    }
    if (a0) {
        *((f32 *) a0) = (v10[0] + v20[0]) * 0.5f;
    }
    if (a1) {
        *((f32 *) a1) = (v10[1] + v20[1]) * 0.5f;
    }
    if (a2) {
        *((f32 *) a2) = (v10[2] + v20[2]) * 0.5f;
    }
    return v34;
}
