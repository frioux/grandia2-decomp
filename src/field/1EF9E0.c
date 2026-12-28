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
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 time;
    s32 unkC;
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
    s32 unk8;
    s32 color;
} Haze;

void func_00222500(s32, f32);
void func_00222148(s32);
void func_002221E0(f32, f32, f32, f32);
Haze *func_00221DC0(s32);

void func_001EF9E0(OccEntry *o) {
    OccFog *s = (OccFog *)((u8 *)(o) + 0x20);
    s32 color;
    f32 r;
    s32 cr, cg, cb;
    f32 range[4];
    f32 z[4];
    Haze *h;

    s->count++;
    r = (f32)s->count / (f32)s->time;
    cr = s->colorFrom[0] + (s32)(s->colorStep[0] * r);
    cg = s->colorFrom[1] + (s32)(s->colorStep[1] * r);
    cb = s->colorFrom[2] + (s32)(s->colorStep[2] * r);
    range[0] = s->rangeFrom[0] + s->rangeStep[0] * r;
    range[1] = s->rangeFrom[1] + s->rangeStep[1] * r;
    z[0] = s->zFrom[0] + s->zStep[0] * r;
    z[1] = s->zFrom[1] + s->zStep[1] * r;
    color = (cr << 16) + (cg << 8) + cb;
    switch (s->mode) {
    case 0:
        if (s->count == s->time) {
            func_00222500(s->color, s->range[0]);
        } else {
            func_00222500(s->color, range[0]);
        }
        break;
    case 1:
        if (s->count == s->time) {
            func_00222148(s->color);
            func_002221E0(s->z[0], s->range[0], s->z[1], s->range[1]);
        } else {
            func_00222148(color);
            func_002221E0(z[0], range[0], z[1], range[1]);
        }
        break;
    case 2:
        h = func_00221DC0(1);
        if (s->count == s->time) {
            h->color = s->color;
            h->unk4 = s->range[0];
        } else {
            h->unk4 = range[0];
            h->color = s->color;
        }
        break;
    }
}
