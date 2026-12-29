#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

void BtlMod106CameraShot2(s32 a0, s32 a1) {
    s32 v8;
    if (!(M(s32, a1, 0x8))) {
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        M(s32, a0, 0x54) = 0x800;
        M(s32, a1, 0x8)++;
    }
    v8 = ((M(s32, M(s32, a1, 0xc), 0x118)) + 36);
    M(Block12, a0, 52) = M(Block12, v8, 12);
}
