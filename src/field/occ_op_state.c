/* Occasion handlers: state sets, movies and backgrounds. */
#include "common.h"
#include "field_occ.h"

/* the fog of one time of day, in the map's camera settings */
typedef struct {
    u8 unk0[0x58];
    f32 color[3];
    f32 z0;
    f32 z1;
    f32 z2;
    f32 z3;
} TimeFog;

typedef struct {
    u8 unk0[0x4C];
    TimeFog *fogs;
} FldCamConfig;

typedef struct {
    u8 pad0;
    u8 flags;
} PartyState;

extern u8 *gSaveTimeOfDayPtr;
extern s32 gFieldInputLock;
s32 EvtFlagSetByType(s16, s16, s32);
FieldActor *PartyGetMemberById(s32);
void PartyTrailRefill(void);
void FogSetColor(s32);
void FogSetRange(f32, f32, f32, f32);
void FogGetColor(s32 *);
void FogGetRange(f32 *, f32 *, f32 *, f32 *);
FldCamConfig *FldCamConfigGet(void);
void MiniGameStart(void);
void LaneGameStart(void);
PartyState *PartyGetState(void);
extern void FieldCallProgram(s32);
extern FldBg *FldBgFindById(s16);
extern void FldBgLoadTextures(s16);
extern s32 FldBgReleaseTextures(s16);

/* one change of the field's state (OCC_SET_*): a flag, the input lock, the followers, fog, a mini game */
void OccStateSetForwardStart(OccEntry *o) {
    OccStateSet *s = &o->params.stateSet;
    s32 i;
    FieldActor *e;
    PartyState *p;
    s32 c;
    f32 range[4];
    f32 z[4];
    TimeFog *fog;
    s32 r, g, b;
    s32 cr, cg, cb;

    o->timer = 0;
    switch (o->params.stateSet.action) {
    case OCC_SET_FLAG:
        if ((u16)(s->flagType - 4) < 3) {
            EvtFlagSetByType(s->flagType, s->flagId, s->on);
        }
        break;
    case OCC_SET_INPUT_LOCK:
        EvtFlagSetByType(1, 0xF0, s->on);
        if (s->on != 0) {
            gFieldInputLock |= 1;
        }
        if (o->flags & OCC_OPTION_1) {
            EvtFlagSetByType(1, 0xC2, s->on);
        }
        {
            FieldActor *p = PartyMemberGet(0);
            p->vector[0] = 0;
            p->vector[1] = 0;
            p->vector[2] = 0;
        }
        break;
    case OCC_SET_FOLLOWERS_STOP:
        for (i = 1; i < 8; i++) {
            e = PartyGetMemberById(i);
            if (e != 0) {
                if (s->on == 0) {
                    e->mode = 0;
                } else {
                    e->mode = 1;
                    e->vector[0] = 0;
                    e->vector[1] = 0;
                    e->vector[2] = 0;
                }
            }
        }
        if (s->on == 0) {
            PartyTrailRefill();
        }
        break;
    case OCC_SET_MAP_FOG:
        FogGetColor(&c);
        FogGetRange(z, range, &z[1], &range[1]);
        s->colorFrom[0] = (c >> 16) & 0xFF;
        s->colorFrom[1] = (c >> 8) & 0xFF;
        s->colorFrom[2] = c & 0xFF;
        s->rangeFrom[0] = range[0];
        s->rangeFrom[1] = range[1];
        s->zFrom[0] = z[0];
        s->zFrom[1] = z[1];
        fog = (TimeFog *)(*gSaveTimeOfDayPtr * sizeof(TimeFog) + (s32)FldCamConfigGet()->fogs);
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
    case OCC_SET_MINI_GAME:
        MiniGameStart();
        break;
    case OCC_SET_LANE_GAME:
        LaneGameStart();
        break;
    case OCC_SET_PARTY_STATE:
        p = PartyGetState();
        if (s->on == 0) {
            p->flags &= ~1;
        } else {
            p->flags |= 1;
        }
        break;
    }
}

/* a frame of the fog fading back to the map's fog for the time of day */
void OccStateSetForward(OccEntry *o) {
    OccStateSet *s = &o->params.stateSet;
    f32 range[4];
    f32 z[4];
    s32 cr;
    s32 cg;
    s32 cb;
    s32 color;
    f32 r;
    TimeFog *e;

    if (o->params.stateSet.action != OCC_SET_MAP_FOG) {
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
        FldCamConfig *m = FldCamConfigGet();

        /* matching quirk: an integer sum, not &m->fogs[n], to get the operand
           order */
        e = (TimeFog *)(*gSaveTimeOfDayPtr * sizeof(TimeFog) + (u32)m->fogs);
        FogSetColor(((s32)(e->color[0] * 255.0f) << 16) + ((s32)(e->color[1] * 255.0f) << 8) +
                      (s32)(e->color[2] * 255.0f));
        FogSetRange(e->z0, e->z2, e->z1, e->z3);
    } else {
        FogSetColor(color);
        FogSetRange(z[0], range[0], z[1], range[1]);
    }
}

/* plays a movie */
void OccMovieForward(OccEntry *o) {
    FieldCallProgram(o->params.movie.movie);
}

/* shows a background picture, or releases it */
s32 OccBgForward(OccEntry *o) {
    OccBg *args = &o->params.bg;
    FldBg *bg;

    if (args->release == 0) {
        FldBgLoadTextures(o->params.bg.id);
        bg = FldBgFindById(o->params.bg.id);
        if (bg != 0) {
            bg->x = args->x;
            bg->y = args->y;
            bg->scale[0] = args->scaleX;
            bg->scale[1] = args->scaleY;
            bg->angle = args->angle;
        }
    } else {
        return FldBgReleaseTextures(o->params.bg.id);
    }
}
