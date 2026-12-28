#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct {
    s32 w[3];
} Block12;

void func_01582798(s32 a0, s32 a1, f32 a2) {
    s32 vC;
    f32 v10;
    f32 v14;
    s32 v18;
    s32 v1C;
    s16 v20;
    s16 v22;
    s16 v24;
    s16 v26;
    s16 v28;
    s16 v2A;
    s16 v2C;
    s16 v2E;
    s16 v30;
    s16 v32;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    f32 v40[4];
    f32 v50;
    s32 v54;
    s32 v58;
    s32 v5C;
    f32 v60[4];
    njControl3D(16);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v2A = 0;
    v28 = 0;
    v2E = 255;
    v2C = 255;
    v20 = (v22 = (s16) M(f32, a1, 0xa4));
    v24 = (v26 = v20 >> 1);
    v30 = 0;
    v32 = 0;
    v58 = a0 + 248;
    v5C = (u8 *) (&v20);
    v40[3] = (v50 = 1.0f);
    v54 = 0;
    v18 = a0 + 0x5cc;
    v1C = a0 + 0x94c;
    while (((u32) v18) < v1C) {
        vC = 0;
        while (vC < 6) {
            *((Block12 *) ((u8 *) v40)) = M(Block12, v18, 4);
            v10 = ((f32) ((*((s32 *) v18)) - (vC * 2))) * 0.5f;
            v14 = v10 * M(f32, a1, 0xb8);
            v40[0] = v40[0] + (M(f32, v18, 0x10) * v14);
            v40[1] = v40[1] + (((M(f32, v18, 0x14) * M(f32, a1, 0xb4)) * v10) - (((M(f32, a1, 0xbc) * 0.5f) * v10) * v10));
            v40[2] = v40[2] + (M(f32, v18, 0x18) * v14);
            v60[0] = (a2 * 0.5f) * (1.0f - ((((f32) vC) * 0.5f) / 6.0f));
            if (v40[1] < 1e+01f) {
                v60[0] = 0.0f;
            } else
                if (v40[1] < 5e+01f) {
                v60[0] = v60[0] * ((v40[1] - 1e+01f) / 4e+01f);
            }
            v60[1] = (v60[2] = (v60[3] = v60[0]));
            njSetConstantMaterial((u8 *) v60);
            njDrawSprite3D((u8 *) v40, 0, 50);
            vC = vC + 1;
        }
        v18 = v18 + 28;
    }
}
