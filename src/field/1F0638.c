#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccOnce {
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
} OccOnce;

typedef struct OnceChr {
    u8 pad0[6];
    s16 stop;
    u8 pad8[0xC];
    f32 vel[3];
} OnceChr;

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

typedef struct OnceFlags {
    u8 pad0;
    u8 flags;
} OnceFlags;

extern u8 *D_00236E44;
extern s32 D_002397F4;
s32 EvtFlagSetByType(s16, s16, s32);
OnceChr *PartyMemberGet(s32);
OnceChr *PartyGetMemberById(s32);
void PartyTrailRefill(void);
void FogGetColor(s32 *);
void FogGetRange(f32 *, f32 *, f32 *, f32 *);
FogMap *FldCamConfigGet(void);
void func_0022C0A8(void);
void func_0022FAE0(void);
OnceFlags *PartyGetState(void);

void OccStateSetForwardStart(OccEntry *o) {
    OccOnce *s = (OccOnce *)((u8 *)(o) + 0x20);
    s32 i;
    OnceChr *e;
    OnceFlags *p;
    s32 c;
    f32 range[4];
    f32 z[4];
    FogEntry *fog;
    s32 r, g, b;
    s32 cr, cg, cb;

    o->timer = 0;
    switch (((OccOnce *)((u8 *)(o) + 0x20))->kind) {
    case 0:
        if ((u16)(s->type - 4) < 3) {
            EvtFlagSetByType(s->type, s->id, s->on);
        }
        break;
    case 1:
        EvtFlagSetByType(1, 0xF0, s->on);
        if (s->on != 0) {
            D_002397F4 |= 1;
        }
        if (o->flags & 0x100) {
            EvtFlagSetByType(1, 0xC2, s->on);
        }
        {
            OnceChr *p = PartyMemberGet(0);
            p->vel[0] = 0;
            p->vel[1] = 0;
            p->vel[2] = 0;
        }
        break;
    case 2:
        for (i = 1; i < 8; i++) {
            e = PartyGetMemberById(i);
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
            PartyTrailRefill();
        }
        break;
    case 3:
        FogGetColor(&c);
        FogGetRange(z, range, &z[1], &range[1]);
        s->colorFrom[0] = (c >> 16) & 0xFF;
        s->colorFrom[1] = (c >> 8) & 0xFF;
        s->colorFrom[2] = c & 0xFF;
        s->rangeFrom[0] = range[0];
        s->rangeFrom[1] = range[1];
        s->zFrom[0] = z[0];
        s->zFrom[1] = z[1];
        fog = (FogEntry *)(*D_00236E44 * 0x74 + (s32)FldCamConfigGet()->entries);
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
        p = PartyGetState();
        if (s->on == 0) {
            p->flags &= ~1;
        } else {
            p->flags |= 1;
        }
        break;
    }
}
