#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern s32 func_016532B8(s32, s32);

void func_01651538(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10[4];
    s32 v20;
    s32 v24;
    s32 v28;
    f32 v2C;
    v8 = (a0 + 48);
    vC = M(s32, M(s32, a0, 0x4), 0x2c);
    ModelPlistScrollUv(M(s32, M(s32, vC, 0x4), 0x4), M(s16, a0, 0xdc), M(s16, a0, 0xe0));
    vC = M(s32, vC, 0x30);
    ModelPlistScrollUv(M(s32, M(s32, vC, 0x4), 0x4), M(s16, a0, 0xe4), M(s16, a0, 0xe8));
    M(s32, a0, 0xec) = ((M(s32, a0, 0xec)) + (M(s32, a0, 0xd4)));
    M(s32, a0, 0xf0) = ((M(s32, a0, 0xf0)) + (M(s32, a0, 0xd8)));
    switch (M(s32, a0, 0x198)) {
    case 0:
        if (M(s32, a1, 0xc) == *(s32 *)v8) {
            M(s32, a0, 0x198)++;
        }
        *(Block12 *)((u8 *)v10) = M(Block12, a0, 244);
        njCalcVector((a0 + 0x10c), ((u8 *)v10), (a0 + 244));
        *(Block12 *)((u8 *)v10) = M(Block12, a0, 0x100);
        njCalcVector((a0 + 0x14c), ((u8 *)v10), (a0 + 0x100));
        break;
    case 1:
        if (M(s32, a1, 0xc) == M(s32, v8, 0x4)) {
            v28 = 0;
            v24 = M(s32, a0, 0x190);
            while (v28 < M(s32, a0, 0x194)) {
                func_016532B8(v24, v8);
                v28 = (v28 + 1);
                v24 = (v24 + 140);
            }
            M(s32, a0, 0x198)++;
        }
        break;
    case 2:
        v28 = 0;
        v24 = M(s32, a0, 0x190);
        while (v28 < M(s32, a0, 0x194)) {
            v20 = (v24 + 92);
            *(Block12 *)((u8 *)v10) = *(Block12 *)v20;
            njCalcVector((v24 + 28), ((u8 *)v10), v20);
            v20 = (v20 + 12);
            *(Block12 *)((u8 *)v10) = *(Block12 *)v20;
            njCalcVector((v24 + 28), ((u8 *)v10), v20);
            v20 = (v20 + 12);
            *(Block12 *)((u8 *)v10) = *(Block12 *)v20;
            njCalcVector((v24 + 28), ((u8 *)v10), v20);
            v20 = (v20 + 12);
            *(Block12 *)((u8 *)v10) = *(Block12 *)v20;
            njCalcVector((v24 + 28), ((u8 *)v10), v20);
            v20 = (v20 + 12);
            *(f32 *)v24 = (*(f32 *)v24 + (M(f32, v24, 0xc) * M(f32, v24, 0x18)));
            M(f32, v24, 0x4) = (M(f32, v24, 0x4) + (M(f32, v24, 0x10) * M(f32, v24, 0x18)));
            M(f32, v24, 0x8) = (M(f32, v24, 0x8) + (M(f32, v24, 0x14) * M(f32, v24, 0x18)));
            v28 = (v28 + 1);
            v24 = (v24 + 140);
        }
        if (M(s32, a1, 0xc) == M(s32, v8, 0x8)) {
            M(s32, a0, 0x198)++;
        }
        break;
    case 3:
        v2C = (1.0f - (((f32)((M(s32, a1, 0xc)) - (M(s32, v8, 0x8)))) / ((f32)((M(s32, v8, 0xc)) - (M(s32, v8, 0x8))))));
        v2C = (v2C * v2C);
        v28 = 0;
        v24 = M(s32, a0, 0x190);
        while (v28 < M(s32, a0, 0x194)) {
            v20 = (v24 + 92);
            *(Block12 *)((u8 *)v10) = *(Block12 *)v20;
            njCalcVector((v24 + 28), ((u8 *)v10), v20);
            v20 = (v20 + 12);
            *(Block12 *)((u8 *)v10) = *(Block12 *)v20;
            njCalcVector((v24 + 28), ((u8 *)v10), v20);
            v20 = (v20 + 12);
            *(Block12 *)((u8 *)v10) = *(Block12 *)v20;
            njCalcVector((v24 + 28), ((u8 *)v10), v20);
            v20 = (v20 + 12);
            *(Block12 *)((u8 *)v10) = *(Block12 *)v20;
            njCalcVector((v24 + 28), ((u8 *)v10), v20);
            v20 = (v20 + 12);
            *(f32 *)v24 = (*(f32 *)v24 + ((M(f32, v24, 0xc) * M(f32, v24, 0x18)) * v2C));
            M(f32, v24, 0x4) = (M(f32, v24, 0x4) + ((M(f32, v24, 0x10) * M(f32, v24, 0x18)) * v2C));
            M(f32, v24, 0x8) = (M(f32, v24, 0x8) + ((M(f32, v24, 0x14) * M(f32, v24, 0x18)) * v2C));
            v28 = (v28 + 1);
            v24 = (v24 + 140);
        }
    }
}
