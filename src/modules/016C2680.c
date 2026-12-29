#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void BtlMod16CCameraShot2(s32 a0, s32 a1) {
    s32 v8;
    if (!(M(s32, a1, 0x8))) {
        v8 = ((M(s32, a1, 0xc)) + 0x108);
        M(f32, a0, 0x58) = 9e+02f;
        M(Block12, a0, 52) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, *(s32 *)v8, 0x18), 0x58)]), 128);
        M(f32, a0, 0x38) = 1.5e+02f;
        M(s32, a0, 0x4c) = 0x3400;
        M(s32, a0, 0x50) = 0x8000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
