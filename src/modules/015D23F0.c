#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00100598[];
extern u8 D_00101970[];

void func_015D23F0(s32 a0, s32 a1) {
    s32 v8;
    f32 vC;
    v8 = ((M(s32, a1, 0xc)) + 0x108);
    switch (M(s32, a1, 0x8)) {
    case 0:
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
    case 1:
        if (M(s32, a1, 0x4) < *(s32 *)v8) {
            vC = (((*(f32 (**)(s32))D_00100598)((((M(s32, a1, 0x4)) * 0x8000) / (*(s32 *)v8))) * 0.5f) + 0.5f);
            M(f32, a0, 0x34) = (M(f32, a0, 0xc) + (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * M(f32, v8, 0x4)) * vC));
            M(f32, a0, 0x38) = (M(f32, a0, 0x10) + (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * M(f32, v8, 0x4)) * vC));
            M(f32, a0, 0x3c) = (M(f32, a0, 0x14) + (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * M(f32, v8, 0x4)) * vC));
            M(s32, a1, 0x4)++;
        } else {
            M(Block12, a0, 52) = M(Block12, a0, 12);
            M(s32, a1, 0x8)++;
        }
        break;
    }
}
