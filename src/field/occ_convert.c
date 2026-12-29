/* Converting the map's occasion records into objects. */
#include "common.h"
#include "field_occ.h"

/* An occasion as the map has it. What the words, bytes, arguments and values
 * mean depends on the kind. */
typedef struct {
    u16 word[14];
    u8 byte[4];
    u16 arg[4];
    f32 value[4];
    u8 option[4];       /* OCC_OPTION_* */
    s32 ref;            /* a message, map or texture */
    u16 id;
    u16 areaId;
    s16 kind;
    u16 flags;          /* loops, has a condition, two-way */
    u16 cond[7];        /* an OccCond */
    u16 startDelay;
    u16 delay;
    u16 pad5A;
} MapOccRecord;

void OccSetCount(s32);

/* turns the map's records into occasions, unpacking each kind's parameters (angles come in degrees) */
void OccConvertRecords(MapOccRecord *records, s32 count) {
    s32 i;
    s32 j;
    u16 v;
    MapOccRecord *r;
    OccEntry *o;

    for (i = 0; i < count; i++) {
        r = &records[i];
        o = OccGet(i);
        o->state = OCC_STATE_ASLEEP;
        o->id = r->id;
        o->kind = r->kind;
        o->startDelay = r->startDelay;
        o->delay = r->delay;
        o->backDelay = 0;
        o->areaId = r->areaId;
        for (j = 0; j < 7; j++) {
            ((u16 *)&o->cond)[j] = r->cond[j];
        }
        o->flags = r->flags & (OCC_FLAG_LOOPS | OCC_FLAG_CONDITION | 4);
        if (r->option[0]) o->flags |= OCC_OPTION_1;
        if (r->option[1]) o->flags |= OCC_OPTION_2;
        if (r->option[2]) o->flags |= OCC_OPTION_3;
        if (r->option[3]) o->flags |= OCC_OPTION_4;
        switch ((s16)r->kind) {
        case OCC_KIND_SCRIPT: {
            OccScript *p = &o->params.script;

            p->msg = (u16)r->ref;
            p->unk2 = 1;
            p->pos[0] = r->value[0];
            p->pos[1] = r->value[1];
            p->pos[2] = r->value[2];
            break;
        }
        case OCC_KIND_MAP_JUMP: {
            OccMapJump *p = &o->params.mapJump;

            p->map = (u16)r->ref;
            p->entrance = r->arg[0];
            p->fade = r->byte[0];
            p->fadeTime = r->word[0];
            p->walkDir = r->byte[1];
            p->compassZone = r->word[5];
            p->x = (s16)r->word[10];
            p->z = (s16)r->word[11];
            break;
        }
        case OCC_KIND_MOVE:
        case OCC_KIND_SCALE: {
            OccTween *p = &o->params.tween;

            if (o->flags & OCC_OPTION_2) o->flags |= OCC_FLAG_TWO_WAY;
            p->target = r->byte[0];
            p->ease = r->byte[1];
            p->id = r->arg[0];
            p->part = r->arg[1];
            p->last = r->arg[2];
            p->to.f[0] = r->value[0];
            p->to.f[1] = r->value[1];
            p->to.f[2] = r->value[2];
            p->time = r->word[0];
            p->accel = r->value[3];
            p->interval = r->word[1];
            o->backDelay = r->word[2];
            p->seForward = r->word[3];
            p->seBackward = r->word[4];
            break;
        }
        case OCC_KIND_ROTATE: {
            OccTween *p = &o->params.tween;

            if (o->flags & OCC_OPTION_2) o->flags |= OCC_FLAG_TWO_WAY;
            p->target = r->byte[0];
            p->ease = r->byte[1];
            p->id = r->arg[0];
            p->part = r->arg[1];
            p->last = r->arg[2];
            if (p->ease == 0) {
                p->to.i[0] = (double)r->value[0] * 65536.0 / 360.0;
                p->to.i[1] = (double)r->value[1] * 65536.0 / 360.0;
                p->to.i[2] = (double)r->value[2] * 65536.0 / 360.0;
            } else {
                p->to.f[0] = r->value[0];
                p->to.f[1] = r->value[1];
                p->to.f[2] = r->value[2];
            }
            p->time = r->word[0];
            p->accel = r->value[3];
            p->interval = r->word[1];
            o->backDelay = r->word[2];
            break;
        }
        case OCC_KIND_SWITCH: {
            OccSwitch *p = &o->params.sw;

            p->target = r->byte[0];
            p->mode = r->byte[1];
            p->id = r->arg[0];
            p->part = r->arg[1];
            p->last = r->arg[2];
            p->time = r->word[0];
            p->interval = r->word[1];
            p->ramp = r->byte[2];
            p->prewarm = r->word[2];
            break;
        }
        case OCC_KIND_ALPHA: {
            OccTween *p = &o->params.tween;

            if (o->flags & OCC_OPTION_1) o->flags |= OCC_FLAG_TWO_WAY;
            p->target = r->byte[0];
            p->ease = r->byte[1];
            p->id = r->arg[0];
            p->last = r->word[0];
            p->to.f[0] = r->value[0];
            p->time = r->word[1];
            o->backDelay = r->word[3];
            break;
        }
        case OCC_KIND_MOTION: {
            OccMotion *p = &o->params.motion;

            p->target = r->byte[0];
            p->id = r->arg[0];
            v = r->word[2];
            if (v == 0) v = r->arg[1];
            p->mot = v;
            p->secondSet = r->word[0];
            p->loops = r->word[1];
            break;
        }
        case OCC_KIND_MOTION_CTRL: {
            OccMotionCtrl *p = &o->params.motionCtrl;

            p->action = r->byte[2];
            p->target = r->byte[0];
            p->id = r->arg[0];
            p->op = r->byte[1];
            p->speed = r->value[0];
            p->table = r->word[0];
            break;
        }
        case OCC_KIND_PART_FLIP: {
            OccPartFlip *p = &o->params.partFlip;

            if (o->flags & OCC_OPTION_1) o->flags |= OCC_FLAG_TWO_WAY;
            p->id = r->arg[0];
            p->first = r->word[0];
            p->last = r->word[1];
            p->period = r->word[2];
            break;
        }
        case OCC_KIND_PATH: {
            OccPath *p = &o->params.path;

            p->path = r->arg[0];
            p->target = r->byte[0];
            p->id = r->arg[1];
            break;
        }
        case OCC_KIND_PART_PAIR: {
            OccPartPair *p = &o->params.partPair;

            o->flags |= OCC_FLAG_TWO_WAY;
            p->id = r->arg[0];
            p->part[0] = r->arg[1];
            p->part[1] = r->arg[2];
            p->mode = r->byte[0];
            switch (r->byte[0]) {
            case 0:
                p->step.i[0] = (double)r->value[0] * 65536.0 / 360.0;
                p->step.i[1] = (double)r->value[1] * 65536.0 / 360.0;
                p->step.i[2] = (double)r->value[2] * 65536.0 / 360.0;
                break;
            case 1:
                p->step.f[0] = r->value[0];
                p->step.f[1] = r->value[1];
                p->step.f[2] = r->value[2];
                break;
            case 2:
                p->step.f[0] = r->value[0];
                p->step.f[1] = r->value[1];
                p->step.f[2] = r->value[2];
                break;
            }
            p->lag = r->word[0];
            switch (r->byte[1]) {
            case 0:
            default:
                p->count = 6;
                break;
            case 1:
                p->count = 10;
                break;
            }
            p->delay = r->word[2];
            o->backDelay = r->word[3];
            p->se = r->byte[2];
            break;
        }
        case OCC_KIND_TRAP: {
            OccTrap *p = &o->params.trap;

            p->damage = r->byte[0];
            p->knock = r->byte[1];
            p->dir = r->byte[2];
            p->size = r->byte[3];
            p->depth = r->value[0];
            break;
        }
        case OCC_KIND_CAM_HIDE: {
            OccCamHide *p = &o->params.camHide;

            p->id = r->arg[0];
            p->pitch[0] = r->value[0];
            p->part = r->arg[1];
            p->pitch[1] = r->value[1];
            p->last = r->arg[2];
            p->yaw[0] = r->value[2];
            p->area = r->arg[3];
            p->yaw[1] = r->value[3];
            p->shown = -1;
            break;
        }
        case OCC_KIND_CAM_SCRIPT: {
            OccCamScript *p = &o->params.camScript;

            p->mode = r->byte[0];
            p->script = r->arg[0];
            p->pos[0] = (s16)r->word[10];
            p->pos[1] = (s16)r->word[11];
            p->pos[2] = (s16)r->word[12];
            p->extra[0] = r->word[0];
            p->extra[1] = r->word[1];
            p->at[0] = r->value[0];
            o->backDelay = r->word[2];
            p->at[1] = r->value[1];
            p->extra[2] = r->word[3];
            p->at[2] = r->value[2];
            p->extra[3] = r->word[4];
            break;
        }
        case OCC_KIND_SHAKE: {
            OccShake *p = &o->params.shake;

            p->id = (u8)r->arg[0];
            p->part = (u8)r->word[0];
            p->delay[0] = (u8)r->word[1];
            p->delay[1] = (u8)r->word[2];
            p->delay[2] = (u8)r->word[3];
            p->amp[0] = (double)r->value[0] * 65536.0 / 360.0;
            p->amp[1] = (double)r->value[1] * 65536.0 / 360.0;
            p->amp[2] = (double)r->value[2] * 65536.0 / 360.0;
            p->accel = (double)r->value[3] * 65536.0 / 360.0;
            p->decayMode = r->byte[0];
            break;
        }
        case OCC_KIND_SOUND: {
            OccPlaySe *p = &o->params.playSe;

            p->se = r->word[0];
            p->unk2 = r->word[1];
            o->flags &= ~OCC_FLAG_LOOPS;
            break;
        }
        case OCC_KIND_OBJ_PARAM: {
            OccObjParam *p = &o->params.objParam;

            p->id = r->arg[0];
            p->part = r->word[3];
            p->last = r->word[0];
            p->type = r->byte[1];
            p->op = r->byte[0];
            p->value = r->value[0];
            p->time = r->word[1];
            p->slot = r->word[2];
            p->on = r->byte[2];
            break;
        }
        case OCC_KIND_CHR_FLAG: {
            OccChrFlag *p = &o->params.chrFlag;

            p->id = r->arg[0];
            p->op = r->byte[0];
            p->aiMode = r->byte[1];
            p->clear = r->byte[2];
            p->target = r->byte[3];
            break;
        }
        case OCC_KIND_LADDER: {
            OccLadder *p = &o->params.ladder;

            p->end0[0] = (s16)r->word[10];
            p->end0[1] = r->value[1];
            p->end0[2] = (s16)r->word[11];
            p->end1[0] = p->end0[0];
            p->end1[1] = r->value[0];
            p->end1[2] = p->end0[2];
            p->angle = r->value[2];
            break;
        }
        case OCC_KIND_CHR_MOVE: {
            OccChrMove *p = &o->params.chrMove;

            p->target = r->byte[0];
            p->pos[0] = r->value[0];
            p->id = r->arg[0];
            p->pos[1] = r->value[1];
            p->area = r->arg[1];
            p->pos[2] = r->value[2];
            p->yaw = r->word[10];
            p->speed = r->value[3];
            p->mode = r->byte[2];
            p->time = r->word[0];
            break;
        }
        case OCC_KIND_FOG_FADE: {
            OccFogFade *p = &o->params.fogFade;

            p->mode = r->byte[0];
            p->range[0] = r->value[0];
            p->to[0] = r->word[0];
            p->z[0] = r->value[1];
            p->to[1] = r->word[1];
            p->z[1] = r->value[2];
            p->to[2] = r->word[2];
            p->range[1] = r->value[3];
            p->time = r->word[3];
            p->color = (p->to[0] << 16) + (p->to[1] << 8) + p->to[2];
            p->haze = r->word[4];
            break;
        }
        case OCC_KIND_FRAME_ANIM: {
            OccFrameAnim *p = &o->params.frameAnim;

            if (o->flags & OCC_OPTION_1) o->flags |= OCC_FLAG_TWO_WAY;
            p->id = r->arg[0];
            p->texture = r->ref;
            v = r->word[2];
            p->count = r->word[1];
            p->delay = v;
            o->backDelay = r->word[3];
            p->start = r->word[4];
            break;
        }
        case OCC_KIND_LIGHT: {
            OccTween *p = &o->params.tween;

            if (o->flags & OCC_OPTION_2) o->flags |= OCC_FLAG_TWO_WAY;
            p->target = r->byte[0];
            p->ease = r->byte[1];
            p->id = r->arg[0];
            p->to.f[0] = r->value[0];
            p->to.f[1] = r->value[1];
            p->to.f[2] = r->value[2];
            p->time = r->word[0];
            o->backDelay = r->word[2];
            p->save = r->byte[2];
            break;
        }
        case OCC_KIND_UV_SCROLL: {
            OccUvScroll *p = &o->params.uvScroll;

            p->id = r->arg[0];
            p->u = r->value[0];
            p->part = r->word[0];
            p->v = r->value[1];
            p->last = r->word[1];
            break;
        }
        case OCC_KIND_ATTACH: {
            OccPartTexAttach *p = &o->params.attach;

            p->attach = r->byte[0];
            p->kind = r->byte[1];
            p->owner = r->arg[0];
            p->bone = r->word[0];
            p->prop = r->arg[1];
            p->unkA = r->word[1];
            break;
        }
        case OCC_KIND_STATE_SET: {
            OccStateSet *p = &o->params.stateSet;

            p->action = r->byte[0];
            p->on = r->byte[1];
            p->time = r->word[1];
            p->flagType = r->byte[2];
            p->flagId = r->word[0];
            break;
        }
        case OCC_KIND_MOVIE: {
            OccMovie *p = &o->params.movie;

            p->movie = r->word[0];
            break;
        }
        case OCC_KIND_BG: {
            OccBg *p = &o->params.bg;

            p->id = r->word[0];
            p->release = r->byte[0];
            p->scaleY = r->value[0];
            p->x = r->word[10];
            p->scaleX = r->value[1];
            p->y = r->word[11];
            p->angle = r->value[2];
            break;
        }
        case OCC_KIND_ALPHA_PULSE: {
            OccAlphaPulse *p = &o->params.alphaPulse;

            o->flags |= OCC_FLAG_TWO_WAY;
            p->target = r->byte[0];
            p->ease = r->byte[1];
            p->id = r->arg[0];
            p->last = r->word[0];
            p->alpha = r->word[1];
            p->timeIn = r->word[2];
            p->alphaEnd = r->word[3];
            p->timeOut = r->word[4];
            p->hold = r->word[5];
            p->backTime = r->word[6];
            break;
        }
        case OCC_KIND_PART_COLLAPSE: {
            OccPartCollapse *p = &o->params.partCollapse;

            o->flags |= OCC_FLAG_TWO_WAY;
            p->id = (u8)r->arg[0];
            p->first = (u8)r->word[0];
            p->last = (u8)r->word[1];
            p->ease = r->byte[0];
            p->expand = r->byte[1];
            p->time = (u8)r->word[2];
            p->backTime = (u8)r->word[3];
            p->jitter[0] = (u8)r->word[4];
            p->jitter[1] = (u8)r->word[5];
            p->jitter[2] = (u8)r->word[6];
            break;
        }
        case OCC_KIND_WIPE: {
            OccWipe *p = &o->params.wipe;

            p->in = r->byte[0];
            p->type = r->byte[1];
            p->dir = r->byte[2];
            break;
        }
        case OCC_KIND_RAIN: {
            OccRain *p = &o->params.rain;

            p->action = r->byte[0];
            p->start.dropCount = r->word[0];
            p->start.top = (s16)r->word[10];
            p->start.bottom = (s16)r->word[11];
            p->start.spread = r->word[1];
            p->start.dropRate = r->value[0];
            p->start.velocity[0] = r->value[1];
            p->start.velocity[1] = r->value[2];
            p->start.velocity[2] = r->value[3];
            p->start.streak = r->word[2];
            p->start.splashMode = r->byte[1];
            p->preroll = r->word[3];
            if (!r->option[1]) p->look[RAIN_CAMERA_MODE] = 0; else p->look[RAIN_CAMERA_MODE] = 1;
            if (!r->option[2]) p->look[RAIN_ADDITIVE] = 0; else p->look[RAIN_ADDITIVE] = 1;
            p->look[RAIN_HEAD_ALPHA] = r->word[4];
            p->look[RAIN_TAIL_ALPHA] = r->word[5];
            p->look[RAIN_HEAD_SHADE] = r->word[6];
            p->look[RAIN_TAIL_SHADE] = r->word[7];
            break;
        }
        case OCC_KIND_MOTION_TIMED: {
            OccMotionTimed *p = &o->params.motionTimed;

            p->target = r->byte[0];
            p->speed = r->value[0];
            p->id = r->arg[0];
            p->nextSpeed = r->value[1];
            p->secondSet = r->word[0];
            p->mot = r->word[1];
            p->nextMot = r->word[2];
            p->turn = r->word[10];
            p->turnEnd = r->word[11];
            break;
        }
        case OCC_KIND_CHR_FLAGS: {
            OccChrFlags *p = &o->params.chrFlags;

            p->target = r->byte[0];
            p->id = r->arg[0];
            p->op[0] = (u8)r->word[1];
            p->op[1] = (u8)r->word[2];
            p->op[2] = (u8)r->word[3];
            p->op[3] = (u8)r->word[4];
            p->op[4] = (u8)r->word[5];
            p->op[5] = (u8)r->word[6];
            p->op[6] = (u8)r->word[0];
            p->op[7] = (u8)r->word[10];
            p->op[8] = (u8)r->word[11];
            p->op[9] = (u8)r->word[12];
            p->op[10] = (u8)r->word[13];
            break;
        }
        case OCC_KIND_LENS_FLARE: {
            OccLensFlare *p = &o->params.lensFlare;

            p->kind = r->word[0];
            p->values[0] = r->word[1];
            p->values[1] = r->word[10];
            p->values[2] = r->word[2];
            p->values[3] = r->word[3];
            break;
        }
        }
    }
    OccSetCount(count);
}
