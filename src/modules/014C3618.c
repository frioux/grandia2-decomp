#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void BtlMod14CCameraShot3(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20[4];
    s32 v30;
    s32 v34;
    s32 pad38;
    s32 v3C;
    s32 v40;
    if (!(M(s32, a1, 0x8))) {
        v3C = 0;
        v34 = ((*(s32 *)btlUnitsPtr) + 0x1bf0);
        v30 = *(s32 *)btlUnitsPtr;
        v40 = 1;
        while (((u32)v30 < v34)) {
            if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v40)) {
                if (!v3C) {
                    *(Block12 *)((u8 *)v20) = M(Block12, v30, 128);
                    *(Block12 *)((u8 *)v10) = *(Block12 *)((u8 *)v20);
                    v3C = (v3C + 1);
                } else {
                    if (M(f32, v30, 0x80) < v10[0]) {
                        v10[0] = M(f32, v30, 0x80);
                    } else if (M(f32, v30, 0x80) > v20[0]) {
                        v20[0] = M(f32, v30, 0x80);
                    }
                    if (M(f32, v30, 0x84) < v10[1]) {
                        v10[1] = M(f32, v30, 0x84);
                    } else if (M(f32, v30, 0x84) > v20[1]) {
                        v20[1] = M(f32, v30, 0x84);
                    }
                    if (M(f32, v30, 0x88) < v10[2]) {
                        v10[2] = M(f32, v30, 0x88);
                    } else if (M(f32, v30, 0x88) > v20[2]) {
                        v20[2] = M(f32, v30, 0x88);
                    }
                }
            }
            v30 = (v30 + 0x254);
            v40 = (v40 << 1);
        }
        M(f32, a0, 0x34) = ((v10[0] + v20[0]) * 0.5f);
        M(f32, a0, 0x38) = ((v10[1] + v20[1]) * 0.5f);
        M(f32, a0, 0x3c) = ((v10[2] + v20[2]) * 0.5f);
        v20[0] = (v20[0] - v10[0]);
        v20[1] = (v20[1] - v10[1]);
        v20[2] = (v20[2] - v10[2]);
        M(f32, a0, 0x58) = njSqrt((((v20[0] * v20[0]) + (v20[1] * v20[1])) + (v20[2] * v20[2])));
        if (M(f32, a0, 0x58) < 8e+02f) {
            M(f32, a0, 0x58) = 8e+02f;
        }
        M(s32, a0, 0x4c) = 0x2000;
        M(s32, a0, 0x50) = ((M(s32, a0, 0x50)) + 0x800);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
