#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;


void BtlMod148CameraShot4(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10[4];
    if (!(M(s32, a1, 0x8))) {
        *(Block12 *)((u8 *)v10) = M(Block12, M(s32, a1, 0xc), 128);
        v10[1] = M(f32, UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 1), 0x4);
        M(f32, a0, 0x58) = 7.2e+02f;
        M(f32, a0, 0x34) = v10[0];
        M(f32, a0, 0x38) = (v10[1] + 0.0f);
        M(f32, a0, 0x3c) = v10[2];
        M(s32, a0, 0x4c) = 0x2c00;
        M(s32, a0, 0x50) = (((s32)((((f32)(syRand())) / 32768.0f) * 16384.0f)) + 0x6000);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
