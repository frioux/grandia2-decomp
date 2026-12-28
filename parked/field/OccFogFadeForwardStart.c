/* score 661. Same code; float registers of the colour deltas and the order
 * of the stores differ. */
#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;
typedef struct OccFog {
    s32 color;
    s16 to[3];
    s16 time;
    u16 haze;
    s16 unkE;
    f32 range[2];
    f32 z[2];
    f32 colorStep[3];
    f32 rangeStep[2];
    f32 zStep[2];
    f32 rangeFrom[2];
    f32 zFrom[2];
    s16 colorFrom[3];
    s16 count;
    s16 mode;
} OccFog;
typedef struct Haze {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    s32 color;
} Haze;
void func_00222518(s32 *, f32 *);
void func_00222178(s32 *);
void func_00222400(f32 *, f32 *, f32 *, f32 *);
Haze *func_00221DC0(s32);

void OccFogFadeForwardStart(OccEntry *o) {
    OccFog *s = (OccFog *) (((u8 *) o) + 0x20);
    f32 range[4];
    f32 z[4];
    s32 c;
    Haze *h;
    s32 g;
    s32 r;
    s32 b;
    switch (s->mode) {
        case 0:
            func_00222518(&c, range);
            range[1] = 0;
            z[0] = 0;
            z[1] = 0;
            break;
        case 1:
            func_00222178(&c);
            func_00222400(z, range, &z[1], &range[1]);
            break;
        case 2:
            h = func_00221DC0(1);
            range[0] = h->unk4;
            h->unk0 = 1;
            c = h->color;
            range[1] = 0;
            z[0] = 0;
            z[1] = 0;
            h->unk8 = s->haze;
            break;
    }
    o->timer = s->time;
    g = (c >> 8) & 0xFF;
    r = (c >> 16) & 0xFF;
    s->colorStep[0] = ((f32) s->to[0]) - ((f32) r);
    b = c & 0xFF;
    s->colorStep[1] = ((f32) s->to[1]) - ((f32) g);
    s->colorStep[2] = ((f32) s->to[2]) - ((f32) b);
    s->rangeStep[0] = s->range[0] - range[0];
    s->rangeStep[1] = s->range[1] - range[1];
    s->zStep[0] = s->z[0] - z[0];
    s->zStep[1] = s->z[1] - z[1];
    s->count = 0;
    do {
        s->colorFrom[0] = r;
    }
    while (0);
    s->colorFrom[1] = g;
    s->colorFrom[2] = b;
    s->rangeFrom[0] = range[0];
    s->rangeFrom[1] = range[1];
    do {
    }
    while (0);
    s->zFrom[0] = z[0];
    s->zFrom[1] = z[1];
}
