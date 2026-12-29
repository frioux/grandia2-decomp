/* Loading the map's sound emitters. */
#include "common.h"

typedef struct {
    u8 unk0[0xC];
    void *model;
} SndModel;

typedef struct {
    u16 id;
    u16 se;
    s8 attachKind;
    s8 attachId;
    s8 shape;
    s8 flags;
    s16 pos[3];
    s16 range;
    s16 pos2[3];
    s16 period;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
} SndEmitterSrc;

typedef struct {
    u16 id;
    u16 se;
    s16 slot;
    s16 state;
    s16 timer;
    s16 shape;
    s16 flags;
    u8 unkE[0x2];
    void *attach;
    union {
        f32 v[3];
        struct {
            f32 x, y, z;
        } at;
    } pos;
    s32 range;
    s32 volume;
    s32 pad28;
    s32 period;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u16 unk36;
    union {
        f32 v[12];
        struct {
            f32 dir[3];
            f32 radius;
        } cone;
    } box;
    s32 unk68;
} SndEmitter;

SndEmitter *SndGetEmitter(s32);
void SndSetEmitterCount(s32);
SndModel *ChrTenantGetChecked(s32);
void *FldObjGet(s32);
s32 AnglesToVec(f32 *, s32, s32);

/* Sets the map's sound sources up from its list of them. */
void FldSndEmitterLoad(SndEmitterSrc *src, s32 n) {
    s32 i;

    SndSetEmitterCount(n);
    for (i = 0; i < n; i++) {
        SndEmitterSrc *s = &src[i];
        SndEmitter *d = SndGetEmitter(i);
        d->id = s->id;
        d->se = s->se;
        d->slot = -1;
        d->state = 0;
        d->timer = 0;
        d->shape = s->shape;
        d->flags = s->flags;
        switch (d->shape) {
        case 1: {
            f32 left;

            left = s->pos[0];
            d->pos.v[0] = (f32)(s->pos[0] + s->pos2[0]) * 0.5f;
            left -= d->pos.v[0];
            d->pos.v[1] = (f32)(s->pos[1] + s->pos2[1]) * 0.5f;
            d->pos.v[2] = (f32)(s->pos[2] + s->pos2[2]) * 0.5f;
            d->box.v[0] = left;
            d->box.v[1] = (f32)s->pos[1] - d->pos.v[1];
            d->box.v[2] = (f32)s->pos[2] - d->pos.v[2];
            d->box.v[3] = (f32)s->pos2[0] - d->pos.v[0];
            d->box.v[4] = (f32)s->pos2[1] - d->pos.v[1];
            d->box.v[5] = (f32)s->pos2[2] - d->pos.v[2];
            break;
        }
        case 2: {
            f32 *b = d->box.cone.dir;
            d->pos.v[0] = s->pos[0];
            d->pos.v[1] = s->pos[1];
            d->pos.v[2] = s->pos[2];
            AnglesToVec(b, (s32)((double)s->pos2[0] * 65536.0 / 360.0), (s32)((double)s->pos2[1] * 65536.0 / 360.0));
            d->box.cone.radius = s->pos2[2];
            break;
        }
        case 0:
        default:
            d->pos.v[0] = s->pos[0];
            d->pos.v[1] = s->pos[1];
            d->pos.v[2] = s->pos[2];
            break;
        }
        switch (s->attachKind) {
        case 0:
            d->attach = 0;
            break;
        case 1:
            d->attach = FldObjGet(s->attachId);
            break;
        case 2:
            d->attach = ChrTenantGetChecked(s->attachId)->model;
            break;
        }
        d->volume = 0xFF;
        d->range = s->range;
        d->period = s->period;
        d->unk68 = 0;
        d->unk30 = s->unk18;
        d->unk32 = s->unk1A;
        d->unk34 = s->unk1C;
        d->unk36 = s->unk1E;
    }
}
