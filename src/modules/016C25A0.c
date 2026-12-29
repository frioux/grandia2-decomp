#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

void BtlMod16CCameraShot(s32 a0, s32 a1) {
    s32 v8;
    if (!(M(s32, a1, 0x8))) {
        v8 = ((M(s32, a1, 0xc)) + 0x108);
        M(f32, a0, 0x58) = 5.5e+02f;
        M(Block12, a0, 52) = M(Block12, M(s32, M(s32, v8, 0x4), 0x96c4), 128);
        M(f32, a0, 0x38) = 1.5e+02f;
        M(s32, a0, 0x4c) = 0x3800;
        M(s32, a0, 0x50) = 0x8000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
