/* score 270. The disc loads the index pointer before the entry list. */
#include "common.h"
/* G: 8 */

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;
typedef struct OccFogTween {
    s16 kind;
    s16 unk2;
    s16 time;
    s16 unk6;
    s32 unk8;
    f32 colorStep[3];
    f32 rangeStep[2];
    f32 zStep[2];
    f32 rangeFrom[2];
    f32 zFrom[2];
    s16 colorFrom[3];
    s16 count;
} OccFogTween;
typedef struct FogEntry {
    u8 pad0[0x58];
    f32 color[3];
    f32 z0;
    f32 z1;
    f32 z2;
    f32 z3;
} FogEntry;
typedef struct FogMap {
    u8 pad0[0x4C];
    FogEntry *entries;
} FogMap;
extern u8 *D_00236E44;

FogMap *func_001FCDD8(void);
void func_00222148(s32);
void func_002221E0(f32, f32, f32, f32);

void OccStateSetForward(OccEntry *o) {
    OccFogTween *s = (OccFogTween *) (((u8 *) o) + 0x20);
    f32 range[4];
    f32 z[4];
    s32 cr;
    s32 cg;
    s32 cb;
    s32 color;
    f32 r;
    FogEntry *e;
    if (((OccFogTween *) (((u8 *) o) + 0x20))->kind != 3) {
        return;
    }
    s->count++;
    r = ((f32) s->count) / ((f32) s->time);
    cr = s->colorFrom[0] + ((s32) (s->colorStep[0] * r));
    cg = s->colorFrom[1] + ((s32) (s->colorStep[1] * r));
    cb = s->colorFrom[2] + ((s32) (s->colorStep[2] * r));
    range[0] = s->rangeFrom[0] + (s->rangeStep[0] * r);
    range[1] = s->rangeFrom[1] + (s->rangeStep[1] * r);
    z[0] = s->zFrom[0] + (s->zStep[0] * r);
    z[1] = s->zFrom[1] + (s->zStep[1] * r);
    color = ((cr << 16) + (cg << 8)) + cb;
    if (s->count == s->time) {
        e = &func_001FCDD8()->entries[*D_00236E44];
        func_00222148(((((s32) (e->color[0] * 255.0f)) << 16) + (((s32) (e->color[1] * 255.0f)) << 8)) + ((s32) (e->color[2] * 255.0f)));
        func_002221E0(e->z0, e->z2, e->z1, e->z3);
    } else {
        func_00222148(color);
        func_002221E0(z[0], range[0], z[1], range[1]);
    }
}
