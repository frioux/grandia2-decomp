#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void BtlMod19FCameraShot11(s32 a0, s32 a1) {
    s32 v8;
    if (!(M(s32, a1, 0x8))) {
        v8 = ((*(s32 *)btlUnitsPtr) + 0xc24);
        M(f32, a0, 0x58) = 512.0f;
        M(Block12, a0, 52) = *(Block12 *)v8;
        M(f32, a0, 0x38) = 4.7e+02f;
        M(s32, a0, 0x4c) = 0x4100;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x8000) & 0xffff);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
