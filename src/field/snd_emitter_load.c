/* Loading the map's sound emitters. */
#include "common.h"
#include "field_model.h"
#include "field_tenant.h"

typedef struct {
    u16 id;
    u16 se;
    s8 attachKind;
    s8 attachId;
    s8 shape;
    s8 flags;
    s16 pos[3];
    s16 range;
    s16 pos2[3];       /* a track's other end; a cylinder's angles and radius */
    s16 period;
    u16 rolloff;
    u16 height;
    u16 scatter;
    u16 periodScatter;
} SndEmitterRecord;

/* snd_manager.h's SndEmitter, with the positions in unions.
 * matching quirk: the track's ends are written through unions, which alias
 * everything; with the shared type the loads move past the stores. */
typedef struct {
    u16 id;
    u16 sound;
    s16 handle;
    s16 state;
    s16 time;
    s16 shape;
    s16 flags;
    u8 padE[0x2];
    void *parent;
    union {
        f32 v[3];
        struct {
            f32 x, y, z;
        } at;
    } origin;
    s32 range;
    s32 volume;
    s32 pad28;
    s32 period;
    u16 rolloff;
    u16 height;
    u16 scatter;
    u16 periodScatter;
    union {
        f32 v[12];
        struct {
            f32 dir[3];
            f32 radius;
        } cone;
    } track;            /* from, to */
    s32 delay;
} EmitterSlot;

EmitterSlot *SndGetEmitter(s32);
void SndSetEmitterCount(s32);
TenantChr *ChrTenantGetChecked(s32);
ChrModel *FldObjGet(s32);
s32 AnglesToVec(f32 *, s32, s32);

/* Sets the map's sound sources up from its list of them. */
void FldSndEmitterLoad(SndEmitterRecord *src, s32 n) {
    s32 i;

    SndSetEmitterCount(n);
    for (i = 0; i < n; i++) {
        SndEmitterRecord *s = &src[i];
        EmitterSlot *d = SndGetEmitter(i);
        d->id = s->id;
        d->sound = s->se;
        d->handle = -1;
        d->state = 0;
        d->time = 0;
        d->shape = s->shape;
        d->flags = s->flags;
        switch (d->shape) {
        case 1: { /* a track */
            f32 left;

            left = s->pos[0];
            d->origin.v[0] = (f32)(s->pos[0] + s->pos2[0]) * 0.5f;
            left -= d->origin.v[0];
            d->origin.v[1] = (f32)(s->pos[1] + s->pos2[1]) * 0.5f;
            d->origin.v[2] = (f32)(s->pos[2] + s->pos2[2]) * 0.5f;
            d->track.v[0] = left;
            d->track.v[1] = (f32)s->pos[1] - d->origin.v[1];
            d->track.v[2] = (f32)s->pos[2] - d->origin.v[2];
            d->track.v[3] = (f32)s->pos2[0] - d->origin.v[0];
            d->track.v[4] = (f32)s->pos2[1] - d->origin.v[1];
            d->track.v[5] = (f32)s->pos2[2] - d->origin.v[2];
            break;
        }
        case 2: { /* a cylinder */
            f32 *b = d->track.cone.dir;
            d->origin.v[0] = s->pos[0];
            d->origin.v[1] = s->pos[1];
            d->origin.v[2] = s->pos[2];
            AnglesToVec(b, (s32)((double)s->pos2[0] * 65536.0 / 360.0), (s32)((double)s->pos2[1] * 65536.0 / 360.0));
            d->track.cone.radius = s->pos2[2];
            break;
        }
        case 0:
        default:
            d->origin.v[0] = s->pos[0];
            d->origin.v[1] = s->pos[1];
            d->origin.v[2] = s->pos[2];
            break;
        }
        switch (s->attachKind) {
        case 0:
            d->parent = 0;
            break;
        case 1:
            d->parent = FldObjGet(s->attachId);
            break;
        case 2:
            d->parent = ChrTenantGetChecked(s->attachId)->model;
            break;
        }
        d->volume = 0xFF;
        d->range = s->range;
        d->period = s->period;
        d->delay = 0;
        d->rolloff = s->rolloff;
        d->height = s->height;
        d->scatter = s->scatter;
        d->periodScatter = s->periodScatter;
    }
}
