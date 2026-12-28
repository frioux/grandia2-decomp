/* score 630 - 1 instructions more than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    u32 flags;
    f32 angle;
    u8 pad8[0xC];
} S2498B8;

typedef struct {
    s32 unk0;
    s32 unk4;
} S249908;

extern s16 D_002498AA;
extern u16 D_0024989C;
extern S2498B8 D_2498B8[];
extern S249908 *D_249908[];
extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);

s32 func_00231588(void) {
    s32 i = D_002498AA;
    S2498B8 *e = &D_2498B8[i];
    u32 flags = e->flags;
    s32 result = 0;

    if ((flags & 1) && __builtin_fabsf(e->angle - 0.0f) < 70.0f) {
        e->flags = flags & ~1;
        result = 1;
        D_249908[i]->unk4 |= 8;
        D_0024989C++;
        SndPlay(SndAlloc(9), 9);
    }
    return result;
}
