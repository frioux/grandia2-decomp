/* score 2080. The box case is scheduled in another order. */
#include "common.h"

typedef struct SndModel {
    u8 pad0[0xC];
    void *model;
} SndModel;

typedef struct SndEmitterSrc {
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

typedef struct SndEmitter {
    u16 id;
    u16 se;
    s16 slot;
    s16 state;
    s16 timer;
    s16 shape;
    s16 flags;
    void *attach;
    f32 pos[3];
    s32 range;
    s32 volume;
    s32 pad28;
    s32 period;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u16 unk36;
    f32 box[12];
    s32 unk68;
} SndEmitter;

SndEmitter *SndGetEmitter(s32);
void SndSetEmitterCount(s32);
SndModel *func_001D5200(s32);
void *func_0020DD80(s32);
void func_002327A8(f32 *, s32, s32);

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
            d->pos[0] = (f32)(s->pos[0] + s->pos2[0]) * 0.5f;
            d->box[0] = (f32)s->pos[0] - d->pos[0];
            d->pos[1] = (f32)(s->pos[1] + s->pos2[1]) * 0.5f;
            d->box[1] = (f32)s->pos[1] - d->pos[1];
            d->pos[2] = (f32)(s->pos[2] + s->pos2[2]) * 0.5f;
            d->box[2] = (f32)s->pos[2] - d->pos[2];
            d->box[3] = (f32)s->pos2[0] - d->pos[0];
            d->box[4] = (f32)s->pos2[1] - d->pos[1];
            d->box[5] = (f32)s->pos2[2] - d->pos[2];
            break;
        }
        case 2: {
            f32 *b = d->box;
            d->pos[0] = s->pos[0];
            d->pos[1] = s->pos[1];
            d->pos[2] = s->pos[2];
            func_002327A8(b, (s32)((double)s->pos2[0] * 65536.0 / 360.0), (s32)((double)s->pos2[1] * 65536.0 / 360.0));
            d->box[3] = s->pos2[2];
            break;
        }
        case 0:
        default:
            d->pos[0] = s->pos[0];
            d->pos[1] = s->pos[1];
            d->pos[2] = s->pos[2];
            break;
        }
        switch (s->attachKind) {
        case 0:
            d->attach = 0;
            break;
        case 1:
            d->attach = func_0020DD80(s->attachId);
            break;
        case 2:
            d->attach = func_001D5200(s->attachId)->model;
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
