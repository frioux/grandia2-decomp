#include "common.h"
#include "field_occ.h"

typedef struct OccFogState {
    s16 kind;
    s16 on;
    s16 time;
    s16 type;
    s16 id;
    s16 unkA;
    f32 colorStep[3];
    f32 rangeStep[2];
    f32 zStep[2];
    f32 rangeFrom[2];
    f32 zFrom[2];
    s16 colorFrom[3];
    s16 count;
} OccFogState;

typedef struct StateSetChr {
    u8 pad0[6];
    s16 stop;
    u8 pad8[0xC];
    f32 vel[3];
} StateSetChr;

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

typedef struct StateSetFlags {
    u8 pad0;
    u8 flags;
} StateSetFlags;

extern u8 *D_00236E44;
extern s32 D_002397F4;
s32 func_001F33D8(s16, s16, s32);
StateSetChr *func_001CEE38(s32);
StateSetChr *func_0020D248(s32);
void func_001CF6F8(void);
void func_00222148(s32);
void func_002221E0(f32, f32, f32, f32);
void func_00222178(s32 *);
void func_00222400(f32 *, f32 *, f32 *, f32 *);
FogMap *func_001FCDD8(void);
void func_0022C0A8(void);
void func_0022FAE0(void);
StateSetFlags *func_001CBB48(void);

void OccStateSetForwardStart(OccEntry *o) {
    OccFogState *s = (OccFogState *)o->params.raw;
    s32 i;
    StateSetChr *e;
    StateSetFlags *p;
    s32 c;
    f32 range[4];
    f32 z[4];
    FogEntry *fog;
    s32 r, g, b;
    s32 cr, cg, cb;

    o->timer = 0;
    switch (((OccFogState *)o->params.raw)->kind) {
    case 0:
        if ((u16)(s->type - 4) < 3) {
            func_001F33D8(s->type, s->id, s->on);
        }
        break;
    case 1:
        func_001F33D8(1, 0xF0, s->on);
        if (s->on != 0) {
            D_002397F4 |= 1;
        }
        if (o->flags & 0x100) {
            func_001F33D8(1, 0xC2, s->on);
        }
        {
            StateSetChr *p = func_001CEE38(0);
            p->vel[0] = 0;
            p->vel[1] = 0;
            p->vel[2] = 0;
        }
        break;
    case 2:
        for (i = 1; i < 8; i++) {
            e = func_0020D248(i);
            if (e != 0) {
                if (s->on == 0) {
                    e->stop = 0;
                } else {
                    e->stop = 1;
                    e->vel[0] = 0;
                    e->vel[1] = 0;
                    e->vel[2] = 0;
                }
            }
        }
        if (s->on == 0) {
            func_001CF6F8();
        }
        break;
    case 3:
        func_00222178(&c);
        func_00222400(z, range, &z[1], &range[1]);
        s->colorFrom[0] = (c >> 16) & 0xFF;
        s->colorFrom[1] = (c >> 8) & 0xFF;
        s->colorFrom[2] = c & 0xFF;
        s->rangeFrom[0] = range[0];
        s->rangeFrom[1] = range[1];
        s->zFrom[0] = z[0];
        s->zFrom[1] = z[1];
        fog = (FogEntry *)(*D_00236E44 * 0x74 + (s32)func_001FCDD8()->entries);
        cr = fog->color[0] * 255.0f;
        cg = fog->color[1] * 255.0f;
        cb = fog->color[2] * 255.0f;
        z[0] = fog->z0;
        range[0] = fog->z2;
        z[1] = fog->z1;
        range[1] = fog->z3;
        s->colorStep[0] = cr - s->colorFrom[0];
        s->colorStep[1] = cg - s->colorFrom[1];
        s->colorStep[2] = cb - s->colorFrom[2];
        s->rangeStep[0] = range[0] - s->rangeFrom[0];
        s->rangeStep[1] = range[1] - s->rangeFrom[1];
        s->zStep[0] = z[0] - s->zFrom[0];
        s->zStep[1] = z[1] - s->zFrom[1];
        o->timer = s->time;
        s->count = 0;
        break;
    case 4:
        func_0022C0A8();
        break;
    case 5:
        func_0022FAE0();
        break;
    case 6:
        p = func_001CBB48();
        if (s->on == 0) {
            p->flags &= ~1;
        } else {
            p->flags |= 1;
        }
        break;
    }
}

/* A frame of state 3, the fog fading to the map's next setting. */
void OccStateSetForward(OccEntry *o) {
    OccFogState *s = (OccFogState *)o->params.raw;
    f32 range[4];
    f32 z[4];
    s32 cr;
    s32 cg;
    s32 cb;
    s32 color;
    f32 r;
    FogEntry *e;

    if (((OccFogState *)o->params.raw)->kind != 3) {
        return;
    }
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
    if (s->count == s->time) {
        FogMap *m = func_001FCDD8();

        /* matching quirk */
        e = (FogEntry *)(*D_00236E44 * sizeof(FogEntry) + (u32)m->entries);
        func_00222148(((s32)(e->color[0] * 255.0f) << 16) + ((s32)(e->color[1] * 255.0f) << 8) +
                      (s32)(e->color[2] * 255.0f));
        func_002221E0(e->z0, e->z2, e->z1, e->z3);
    } else {
        func_00222148(color);
        func_002221E0(z[0], range[0], z[1], range[1]);
    }
}
