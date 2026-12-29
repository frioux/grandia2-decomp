#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void func_014D1258(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    f32 v20[4];
    f32 v30[4];
    v1C = 0;
    v14 = ((*(s32 *)btlUnitsPtr) + 0x1bf0);
    v10 = *(s32 *)btlUnitsPtr;
    v18 = 1;
    while (((u32)v10 < v14)) {
        if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v18)) {
            if (!v1C) {
                *(Block12 *)((u8 *)v30) = M(Block12, v10, 128);
                *(Block12 *)((u8 *)v20) = *(Block12 *)((u8 *)v30);
                v1C = (v1C + 1);
            } else {
                if (M(f32, v10, 0x80) < v20[0]) {
                    v20[0] = M(f32, v10, 0x80);
                } else if (M(f32, v10, 0x80) > v30[0]) {
                    v30[0] = M(f32, v10, 0x80);
                }
                if (M(f32, v10, 0x84) < v20[1]) {
                    v20[1] = M(f32, v10, 0x84);
                } else if (M(f32, v10, 0x84) > v30[1]) {
                    v30[1] = M(f32, v10, 0x84);
                }
                if (M(f32, v10, 0x88) < v20[2]) {
                    v20[2] = M(f32, v10, 0x88);
                } else if (M(f32, v10, 0x88) > v30[2]) {
                    v30[2] = M(f32, v10, 0x88);
                }
            }
        }
        v10 = (v10 + 0x254);
        v18 = (v18 << 1);
    }
    if (a1) {
        *(f32 *)a1 = ((v20[0] + v30[0]) * 0.5f);
    }
    if (a2) {
        *(f32 *)a2 = ((v20[1] + v30[1]) * 0.5f);
    }
    if (a3) {
        *(f32 *)a3 = ((v20[2] + v30[2]) * 0.5f);
    }
}
