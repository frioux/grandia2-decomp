/* Tenants' AI and the walking commands of their scripts. */
#include "common.h"
#include "field_parts.h"
#include "field_vec.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "field_gph.h"
#include "field_tenant.h"
#include "field_party.h"

#define DIFF_TO(r, a, b) \
    if ((b) >= 0) { \
        if ((a) >= 0) { r = (a) - (b); } else { r = -(__builtin_fabsf(a) + (b)); } \
    } else { \
        if ((a) >= 0) { r = (a) + __builtin_fabsf(b); } else { r = (a) - (b); } \
    }
#define DIFF(a, b) ((b) >= 0 ? ((a) >= 0 ? (a) - (b) : -(__builtin_fabsf(a) + (b))) : ((a) >= 0 ? (a) + __builtin_fabsf(b) : (a) - (b)))

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

typedef s32 (*ChrTenantOpFunc)(ChrTenantTrack *script, TenantChr *o, s32 arg2, s32 arg3);

void MtxPushMatrix(s32 matrix);
extern Motion *ChrModelGetMotion(Animated *, s16);
extern s32 SndPlayAt(s32 voice, s32 sound, f32 *pos);
extern void ChrTenantSlotsMoveAdd42(TenantChr *o, s32 a, s32 b, f32 x, f32 y);
extern void ChrTenantSlotsMoveCancel(TenantChr *o);
extern s16 gChrTenantOpRunsAtOnce[];
extern ChrTenantOpFunc gChrTenantOpFuncs[];
extern s32 ChrTenantCanSeeLeader(TenantChr *o);
extern s32 ChrTenantFindAreaPoint(TenantChr *o, f32 *out, s32 far);
extern void ChrTenantAreaGetPoint(TenantChr *c, s32 point, f32 *out);
extern s32 ChrTenantMoveToward(TenantChr *c, f32 *tgt, s32 n, s32 k);
extern void FieldPolarOffset(f32 dist, f32 pitch, f32 yaw, f32 *out);
extern s16 gPartyCount;

void ChrTenantAiSetMode(TenantChr *o, s32 mode);

/* the bytes an AI command of this type takes */
s32 TenantAiTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirTenantAi(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirTenantAi(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirTenantAi(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirTenantAi(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirTenantAi(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirTenantAi(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointTenantAi(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointTenantAi(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWTenantAi(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleTenantAi(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidTenantAi(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddTenantAi(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubTenantAi(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulTenantAi(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3TenantAi(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyTenantAi(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterTenantAi(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeTenantAi(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossTenantAi(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotTenantAi(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisTenantAi(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

void ObjMoveToTenantAi(FieldMover *m, f32 *pos) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];

    m->moved.x = x - m->pos.x;
    m->moved.y = y - m->pos.y;
    m->moved.z = z - m->pos.z;
    m->pos.x = x;
    m->pos.y = y;
    m->pos.z = z;
}

void ObjMoveToXYZTenantAi(FieldMover *m, f32 x, f32 y, f32 z) {
    m->moved.x = x - m->pos.x;
    m->moved.y = y - m->pos.y;
    m->moved.z = z - m->pos.z;
    m->pos.x = x;
    m->pos.y = y;
    m->pos.z = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationTenantAi(FieldObj *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

/* The same from three values. */
void ObjSetRotationXYZTenantAi(FieldObj *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleTenantAi(FieldObj *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleTenantAi(FieldObj *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZTenantAi(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionTenantAi(FieldObj *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZTenantAi(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationTenantAi(FieldObj *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZTenantAi(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleTenantAi(FieldObj *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleTenantAi(FieldObj *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZTenantAi(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateTenantAi(FieldObj *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZTenantAi(FieldObj *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitTenantAi(FieldObj *object, f32 *center, f32 *degrees) {
    FieldVec4 offset;

    offset.x = object->pos[0] - center[0];
    offset.y = object->pos[1] - center[1];
    offset.z = object->pos[2] - center[2];
    offset.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(degrees[0] * 65536.0 / 360.0), (s32)(degrees[1] * 65536.0 / 360.0),
                (s32)(degrees[2] * 65536.0 / 360.0));
    MtxTransformFull(&offset, &offset);
    object->pos[0] = offset.x + center[0];
    object->pos[1] = offset.y + center[1];
    object->pos[2] = offset.z + center[2];
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjScaleByTenantAi(FieldObj *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZTenantAi(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ObjSetAlphaTenantAiModel(FieldObj2 *object, s8 alpha) {
    object->alpha = alpha;
}

void ObjGetAlphaTenantAiModel(FieldObj2 *object, s32 *alpha) {
    *alpha = object->alpha;
}

void ObjSetPositionTenantAiModel(FieldObj2 *object, f32 *pos) {
    object->pos[0] = pos[0];
    object->pos[1] = pos[1];
    object->pos[2] = pos[2];
}

void ObjSetPositionXYZTenantAiModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationTenantAiModel(FieldObj2 *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

/* The same from three values. */
void ObjSetRotationXYZTenantAiModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleTenantAiModel(FieldObj2 *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleTenantAiModel(FieldObj2 *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZTenantAiModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionTenantAiModel(FieldObj2 *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZTenantAiModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationTenantAiModel(FieldObj2 *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZTenantAiModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleTenantAiModel(FieldObj2 *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleTenantAiModel(FieldObj2 *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZTenantAiModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateTenantAiModel(FieldObj2 *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZTenantAiModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitTenantAiModel(FieldObj2 *object, f32 *center, f32 *degrees) {
    FieldVec4 offset;

    offset.x = object->pos[0] - center[0];
    offset.y = object->pos[1] - center[1];
    offset.z = object->pos[2] - center[2];
    offset.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(degrees[0] * 65536.0 / 360.0), (s32)(degrees[1] * 65536.0 / 360.0),
                (s32)(degrees[2] * 65536.0 / 360.0));
    MtxTransformFull(&offset, &offset);
    object->pos[0] = offset.x + center[0];
    object->pos[1] = offset.y + center[1];
    object->pos[2] = offset.z + center[2];
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjScaleByTenantAiModel(FieldObj2 *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZTenantAiModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ObjSetMotionTenantAiModel(FieldObj2 *object, s16 motion, f32 frame) {
    object->motion = motion;
    object->frame = frame;
}

void ObjSetMotionNumberTenantAiModel(FieldObj2 *object, s16 motion) {
    object->motion = motion;
}

f32 ObjGetMotionFrameTenantAiModel(FieldObj2 *object) {
    return object->frame;
}

void ObjSetMotionFrameTenantAiModel(FieldObj2 *object, f32 frame) {
    object->frame = frame;
}

/* holds the motion on its last frame */
void ObjMotionHoldEndTenantAiModel(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion != NULL) {
        if (object->flags & FIELD_MOTION_LOOP) {
            if (object->frame + 2.0f >= motion->frames) {
                object->frame = motion->frames - 2.0f;
            }
        } else {
            if (object->frame + 1.0f >= motion->frames) {
                object->frame = motion->frames - 1.0f;
            }
        }
    }
}

f32 ObjMotionLastFrameTenantAiModel(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ObjSetFlagsTenantAiModel(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->flags |= flags;
        return;
    }
    object->flags &= ~flags;
}

void ObjSetMotionFlagsTenantAiModel(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->motion |= flags;
        return;
    }
    object->motion &= ~flags;
}

/* a sound at a place, freed again if it can not play */
s32 ChrTenantSoundPlayAt(s16 sound, f32 *pos) {
    s32 voice = SndAlloc(sound);

    if (SndPlayAt(voice, sound, pos) == -8) {
        SndFree(voice);
    }
    return voice;
}

/* turns a figure back once its next step would leave the box of its motion */
s32 ChrTenantCheckLeaveArea(TenantChr *o, s32 script) {
    f32 v[4];
    f32 x;
    f32 z;
    FieldActorModel *m;
    if (o->aiState == 0) {
        return 0;
    }
    if (o->vel[0] == 0.0f) {
        if (o->vel[2] == 0.0f) {
            return 0;
        }
    }
    if (o->places[o->style]->x0 <= o->places[o->style]->x1) {
        v[0] = o->places[o->style]->x0;
        v[2] = o->places[o->style]->x1;
    } else {
        v[0] = o->places[o->style]->x1;
        v[2] = o->places[o->style]->x0;
    }
    if (o->places[o->style]->z0 <= o->places[o->style]->z1) {
        v[1] = o->places[o->style]->z0;
        v[3] = o->places[o->style]->z1;
    } else {
        v[1] = o->places[o->style]->z1;
        v[3] = o->places[o->style]->z0;
    }
    m = o->model;
    x = m->pos[0] + o->vel[0];
    if ((v[0] <= x) && (x <= v[2])) {
        z = m->pos[2] + o->vel[2];
        if ((v[1] <= z) && (z <= v[3])) {
            return 0;
        }
    }
    if (((o->state != 4) && (o->state != 8)) && (o->state != 10)) {
        ChrTenantAiSetMode(o, 3);
        {
            TenantRecord *p = o->record;

            if (p != 0) {
                s32 base;
                s32 value;

                base = p->soundBase;
                if (p->soundRange == 0) {
                    value = base;
                } else {
                    value = base + syRand() % o->record->soundRange;
                }
                p->soundTimer = value;
            }
        }
        o->vel[1] = (o->vel[2] = 0.0f);
        o->vel[0] = 0.0f;
        o->dir = (o->turnStep * 65536.0) / 360.0;
        return 1;
    }
    return 0;
}

/* 0 idle, 1 about its business, 2 noticed the leader, 3 alarmed */
void ChrTenantAiSetMode(TenantChr *o, s32 mode) {
    u16 state = mode;

    if ((state == 2 && o->aiState == state) || (o->flags & 0x40)) {
        return;
    }
    if (state == 3 && o->aiState == 2 && o->record != 0) {
        ChrTenantSlotsMoveCancel(o);
        ChrTenantSlotsMoveAdd42(o, 0, 0, 0.0f, 0.0f);
    }
    o->aiState = state;
    o->opDone = 0;
    o->state = 0;
    o->wait = 0;
    if (state == 2 && o->record != 0) {
        ChrTenantSlotsMoveAdd42(o, 0x110000, -1, 0.0f, 0.1f);
        ChrTenantSoundPlayAt(o->record->alertSound, o->model->pos);
    }
}

/* frames until the tenant's next sound */
static inline s32 NextTime(TenantChr *o) {
    s32 base = o->record->soundBase;

    if (o->record->soundRange == 0) {
        return base;
    }
    return base + syRand() % o->record->soundRange;
}

/* Restarts the time until the character makes its sound again. */
static inline void Rearm(TenantChr *o) {
    TenantRecord *sub = o->record;

    sub->soundTimer = NextTime(o);
}

void ChrTenantAiUpdate(TenantChr *o, ChrTenantTrack *script) {
    f32 unused[4];

    if (o->record != 0) {
        if (o->aiState == 1 || o->aiState == 3) {
            if (--o->record->soundTimer <= 0) {
                ChrTenantSoundPlayAt(o->record->sound, o->model->pos);
                Rearm(o);
            }
        }
    }
    if (o->aiState != 0) {
        if (o->aiFlags & 2) {
            ChrTenantAiSetMode(o, 3);
            script = (ChrTenantTrack *)o->motionSets[o->style].motion[3];
        }
    }
    if (o->aiState == 1) {
        if (o->record != 0) {
            if (ChrTenantCanSeeLeader(o) != 0) {
                ChrTenantAiSetMode(o, 2);
                script = (ChrTenantTrack *)o->motionSets[o->style].motion[2];
            }
        }
    }
    while (1) {
        s16 *ops = &script->ops[0].op;
        s16 *args2 = &script->ops[0].arg1;
        s16 *args3 = &script->ops[0].arg2;
        s32 op;
        s16 arg2;
        s16 arg3;
        s32 running;

        goto body;
advance:
        o->state = 0;
        o->opDone++;
        if (o->opDone < 32) {
            goto check;
        }
        if (o->aiState == 0 || o->aiState == 3) {
            o->aiState = 1;
            o->opDone = 0;
            if (o->record != 0) {
                Rearm(o);
            }
            return;
        }
        if (o->aiState == 1 || o->aiState == 2) {
            if (o->aiState == 2) {
                if (o->record != 0) {
                    ChrTenantSlotsMoveCancel(o);
                    ChrTenantSlotsMoveAdd42(o, 0, 0, 0.0f, 0.0f);
                }
            }
            o->opDone = 0;
            o->aiState = 3;
            return;
        }
        o->opDone = 0;
        if (o->record != 0) {
            Rearm(o);
        }
        o->aiState = 1;
        return;
check:
        op = ops[o->opDone * 3];
        if (gChrTenantOpRunsAtOnce[op] != 1) {
            return;
        }
body:
        {
            s16 *p = ops;
            s16 *q = args2;
            s16 *r = args3;

            p += o->opDone * 3;
            q += o->opDone * 3;
            r += o->opDone * 3;
            op = *p;
            arg2 = *q;
            arg3 = *r;
        }
        if (op >= 30) {
            return;
        }
        if (op < 0) {
            return;
        }
        if (gChrTenantOpFuncs[op] == 0) {
            return;
        }
        if (o->record != 0) {
            if (op == 3) {
                arg3 += 2;
            }
            if (op == 6) {
                arg3 += 2;
            }
            if (op == 7) {
                arg2 += 2;
            }
            if (op == 9) {
                arg2 += 2;
            }
            if (op == 11) {
                arg2 += 2;
            }
            if (op == 12) {
                arg2 += 2;
            }
        }
        running = gChrTenantOpFuncs[op](script, o, arg2, arg3);
        if (ChrTenantCheckLeaveArea(o, (s32)script) != 0) {
            return;
        }
        if (o->state == 0) {
            o->wait = 0;
        }
        if (running == 0) {
            goto advance;
        }
        return;
    }
}

/* command that does nothing */
s32 ChrTenantOpNop(ChrTenantTrack *track, TenantChr *op) {
    op->turnStep = op->dir * 360.0 / 65536.0;
    return 0;
}

/* command that ends the track */
s32 ChrTenantOpEnd(ChrTenantTrack *track, TenantChr *op) {
    op->turnStep = op->dir * 360.0 / 65536.0;
    return 0;
}

/* stand for some frames */
s32 ChrTenantOpWait(ChrTenantTrack *track, TenantChr *o, s32 arg2, s32 frames) {
    o->turnStep = o->dir * 360.0 / 65536.0;
    if (o->wait > 0) {
        o->wait--;
    } else if (o->state == 2) {
        o->state = 0;
        if (o->record != 0) {
            o->record->senses &= 0xF7;
        }
        return 0;
    } else {
        o->state = 2;
        o->wait = frames;
        if (arg2 == 1 && o->record != 0) {
            o->record->senses |= 8;
        }
        o->speed = 0;
        o->vel[0] = 0;
        o->vel[2] = 0;
        if (o->area == 0) {
            o->vel[1] = 0;
        }
    }
    return 1;
}

/* walk to a place of the area */
s32 ChrTenantOpWalkToPoint(ChrTenantTrack *track, TenantChr *o, s32 mode, s32 arg3) {
    f32 pos[3];
    f32 unused[3];
    s32 motion;

    if (o->state != 3) {
        o->state = 3;
        motion = mode;
        switch (motion) {
        case 7:
            if (o->places[o->style]->count == 0) {
                motion = 1;
            } else {
                motion = syRand() % o->places[o->style]->count + 1;
            }
            break;
        case 8:
            motion = ChrTenantFindAreaPoint(o, pos, 0);
            break;
        case 9:
            motion = ChrTenantFindAreaPoint(o, pos, 1);
            break;
        }
        ChrTenantAreaGetPoint(o, motion, o->from);
    }
    o->turnStep = o->dir * 360.0 / 65536.0;
    return ChrTenantMoveToward(o, o->from, arg3, 1);
}

/* walk away from where it is */
s32 ChrTenantOpWalkAway(ChrTenantTrack *track, TenantChr *o, s32 mode, s32 arg3) {
    f32 d[4];
    f32 v[4];
    f32 unused[4];
    s32 motion;
    f32 len;
    f32 y;
    f32 n;
    f32 step;
    f32 t;
    f32 k;
    s32 r;
    FieldActorModel *m;

    if (o->state != 4) {
        o->state = 4;
        o->unk28[0] = 0;
        o->unk28[2] = 0;
        o->vel[1] = o->unk28[1] = (arg3 << 1) + 0x40;
        motion = mode;
        switch (motion) {
        case 7:
            if (o->places[o->style]->count == 0) {
                motion = 1;
            } else {
                motion = syRand() % o->places[o->style]->count + 1;
            }
            break;
        case 8:
            motion = ChrTenantFindAreaPoint(o, v, 0);
            break;
        case 9:
            motion = ChrTenantFindAreaPoint(o, v, 1);
            break;
        }
        ChrTenantAreaGetPoint(o, motion, o->from);
        m = o->model;
        d[0] = o->from[0] - m->pos[0];
        d[1] = 0;
        d[2] = o->from[2] - m->pos[2];
        len = njSqrt(__builtin_fabsf(d[0]) * __builtin_fabsf(d[0])
                                        + __builtin_fabsf(d[2]) * __builtin_fabsf(d[2]));
        DIFF_TO(d[1], o->from[1], o->model->pos[1]);
        t = 16.333334f;
        if (__builtin_fabsf(d[1]) > t) {
            v[1] = o->vel[1];
            y = o->model->pos[1];
            n = o->unk28[1] / t;
            while (v[1] > 16.333334f) {
                y += v[1];
                v[1] -= 16.333334f;
            }
            v[0] = 0;
            if (o->from[1] < y) {
                v[0] = DIFF(o->from[1], y);
                v[0] = __builtin_fabsf(v[0]);
            }
            step = 16.333334f;
            k = 0;
            while (v[0] > *&step) { /* matching quirk */
                k += 1.0f;
                v[0] -= k * 16.333334f;
            }
            if (d[1] > 0) {
                o->unk28[0] = len / (n + k - 1.0f);
            } else {
                o->unk28[0] = len / (n + k - 1.0f);
            }
        } else {
            n = o->unk28[1] / t * 2.0f;
            o->unk28[0] = len / n;
        }
        o->unk28[0] = __builtin_fabsf(o->unk28[0]);
        o->flags = (o->flags & 0xFBFF) | 0x2000;
    } else {
        o->flags |= 0x400;
    }
    if (o->flags & 0x2000) {
        r = ChrTenantMoveToward(o, o->from, __builtin_fabsf(o->unk28[0]), 1);
        if (r == 0) {
            r = 1;
            o->flags = (o->flags & 0xDFFF) | 0x400;
            o->aiFlags &= 0xFFFD;
        }
    } else {
        r = ChrTenantMoveToward(o, o->from, __builtin_fabsf(o->unk28[0]), 1);
    }
    o->turnStep = o->dir * 360.0 / 65536.0;
    return r;
}

/* go to a place of the area after standing for some frames */
s32 ChrTenantOpWarpToPoint(ChrTenantTrack *track, TenantChr *o, s32 mode, s32 frames) {
    f32 pos[3];
    f32 d[4];
    s32 motion;
    FieldActorModel *m;

    if (o->wait > 0) {
        o->wait--;
        o->speed = 1.0f;
        o->vel[0] = 0;
        o->vel[1] = 0;
        o->vel[2] = 0;
        if (o->record != 0) {
            ChrTrailFill(((TenantLine *)o->record)->trail, o->model->pos, 0);
        }
    } else if (o->state == 5) {
        o->state = 0;
        o->flags |= 0xC00;
        if (o->flags & 0x4000) {
            o->flags = (o->flags & 0xBFFF) | 1;
        }
        if ((s16)o->flags & 0x8000) {
            o->flags = (o->flags & 0x7FFF) | 4;
        }
        return 0;
    } else {
        o->state = 5;
        o->flags &= 0xF3FF;
        o->wait = frames;
        if (o->flags & 1) {
            o->flags = (o->flags | 0x4000) & 0xF3FE;
        }
        if (o->flags & 4) {
            o->flags = (o->flags & 0xFFFB) | 0x8000;
        }
        switch (mode) {
        case 7:
            if (o->places[o->style]->count == 0) {
                motion = 1;
            } else {
                motion = syRand() % o->places[o->style]->count + 1;
            }
            break;
        case 8:
            motion = ChrTenantFindAreaPoint(o, pos, 0);
            break;
        case 9:
            motion = ChrTenantFindAreaPoint(o, pos, 1);
            break;
        default:
            motion = mode;
            break;
        }
        ChrTenantAreaGetPoint(o, motion, o->from);
        m = o->model;
        d[0] = o->from[0] - m->pos[0];
        d[1] = o->from[1] - m->pos[1];
        d[2] = o->from[2] - m->pos[2];
        d[3] = 0;
        InvSqrt(VuVecDot(d, d));
        o->speed = sqrtf(VuVecDot(d, d));
        o->vel[0] = d[0];
        o->vel[1] = d[1];
        o->vel[2] = d[2];
    }
    o->turnStep = o->dir * 360.0 / 65536.0;
    return 1;
}

/* walk after the party leader */
s32 ChrTenantOpChaseLeader(ChrTenantTrack *track, TenantChr *o, s32 mode, s32 arg3) {
    f32 unused[2][4];
    f32 v[4];
    FieldActor *t;
    FieldActorModel *m;
    f32 yaw;
    f32 dist;

    if (o->state != 6) {
        o->state = 6;
        if (mode == 1) {
            t = PartyMemberGet(gPartyCount - 1);
        } else {
            t = PartyMemberGet(0);
        }
        switch (mode) {
        case 0:
            m = t->model;
            o->from[0] = m->pos[0];
            o->from[1] = m->pos[1] + 64.0f;
            o->from[2] = m->pos[2];
            break;
        case 1:
            m = t->model;
            o->from[0] = m->pos[0];
            o->from[1] = m->pos[1] + 64.0f;
            o->from[2] = m->pos[2];
            break;
        case 2:
            yaw = t->direction * 360.0 / 65536.0 * -1.0 - 135.0;
            dist = njSqrt(45000.0f);
            FieldPolarOffset(dist, 90.0f, yaw, v);
            m = t->model;
            o->from[0] = m->pos[0] + v[0];
            o->from[1] = m->pos[1] + 64.0f;
            o->from[2] = m->pos[2] + v[2];
            break;
        case 3:
            yaw = t->direction * 360.0 / 65536.0 * -1.0 + 135.0;
            dist = njSqrt(45000.0f);
            FieldPolarOffset(dist, 90.0f, yaw, v);
            m = t->model;
            o->from[0] = m->pos[0] + v[0];
            o->from[1] = m->pos[1] + 64.0f;
            o->from[2] = m->pos[2] + v[2];
            break;
        }
    }
    o->turnStep = o->dir * 360.0 / 65536.0;
    return ChrTenantMoveToward(o, o->from, arg3, 1);
}

/* walk at an angle from the leader's direction */
s32 ChrTenantOpWalkByLeaderAngle(ChrTenantTrack *track, TenantChr *o, s32 range, s32 frames) {
    f32 v[4];
    f32 unused[4];
    f32 dist;
    FieldActorModel *m;
    s32 a;
    s32 b;
    s32 yaw;
    f32 len;

    if (o->wait > 0) {
        o->wait--;
        dist = range;
    } else if (o->state == 7) {
        o->state = 0;
        return 0;
    } else {
        FieldActor *t;

        t = PartyMemberGet(0);
        o->state = 7;
        m = o->model;
        o->wait = frames;
        a = 180 - (s32)(m->ang[1] * 360.0 / 65536.0);
        v[0] = t->model->pos[0] - m->pos[0];
        v[1] = t->model->pos[1] - m->pos[1];
        v[2] = -(t->model->pos[2] - m->pos[2]);
        len = njSqrt(njInnerProduct(v, v));
        if (len > 0.0f) {
            yaw = asinf(v[0] / len) * 65536.0 / 6.283184;
            if (v[2] < 0.0f) {
                yaw = 0x8000 - yaw;
            }
        }
        b = (s32)(yaw * 360.0 / 65536.0) - a;
        while (b > 360) {
            b -= 360;
        }
        while (b < -360) {
            b += 360;
        }
        if (b > 180) {
            b -= 360;
        } else if (b < -180) {
            b += 360;
        }
        if (b > 90) {
            b = 90;
        } else if (b < -90) {
            b = -90;
        }
        a += b;
        o->turnStep = a;
        dist = range;
    }
    dist = range;
    FieldPolarOffset(dist, 90.0f, o->turnStep, v);
    o->from[0] = o->model->pos[0] + v[0] * dist;
    o->from[1] = o->model->pos[1];
    o->from[2] = o->model->pos[2] + v[2] * dist;
    ChrTenantMoveToward(o, o->from, range, 1);
    return 1;
}

/* hop towards the leader */
s32 ChrTenantOpHopToLeader(ChrTenantTrack *track, TenantChr *o, s32 range, s32 arg3) {
    f32 v[4];
    f32 unused[4];
    f32 dist = range;
    FieldActorModel *m;
    s32 r;
    s32 half = 0x8000;
    s32 a;
    s32 b;
    s32 yaw;
    f32 len;

    if (o->state != 8) {
        FieldActor *t = PartyMemberGet(0);

        o->state = 8;
        o->unk28[0] = 0.0f;
        o->unk28[2] = 0.0f;
        o->vel[1] = o->unk28[1] = (arg3 << 1) + 0x40;
        m = o->model;
        v[0] = t->model->pos[0] - m->pos[0];
        v[1] = t->model->pos[1] - m->pos[1];
        v[2] = -(t->model->pos[2] - m->pos[2]);
        a = 180 - (s32)(m->ang[1] * 360.0 / 65536.0);
        len = njSqrt(njInnerProduct(v, v));
        if (len > 0.0f) {
            yaw = asinf(v[0] / len) * 65536.0 / 6.283184;
            if (v[2] < 0.0f) {
                yaw = half - yaw;
            }
        }
        b = (s32)(yaw * 360.0 / 65536.0) - a;
        while (b > 360) {
            b -= 360;
        }
        while (b < -360) {
            b += 360;
        }
        if (b > 180) {
            b -= 360;
        } else if (b < -180) {
            b += 360;
        }
        if (b > 90) {
            b = 90;
        } else if (b < -90) {
            b = -90;
        }
        a += b;
        o->turnStep = a;
        o->flags = (o->flags & 0xFBFF) | 0x2000;
    } else {
        o->flags |= 0x400;
    }
    FieldPolarOffset(dist, 90.0f, o->turnStep, v);
    o->from[0] = o->model->pos[0] + v[0] * dist;
    o->from[1] = 0;
    o->from[2] = o->model->pos[2] + v[2] * dist;
    ChrTenantMoveToward(o, o->from, dist, 1);
    if (dist == 1.0f || dist == 0.0f) {
        o->vel[0] = 0.1f;
        o->vel[2] = 0.1f;
    }
    if (r == 0) {
        o->state = 0;
        o->flags = (o->flags & 0xDFFF) | 0x400;
        o->aiFlags &= 0xFFFD;
    }
    return r;
}

/* walk in a random direction */
s32 ChrTenantOpWalkRandomDir(ChrTenantTrack *track, TenantChr *o, s32 range, s32 frames) {
    f32 v[4];
    f32 unused[4];
    f32 dist;
    s32 r2;
    FieldActorModel *m;

    if (o->wait > 0) {
        o->wait--;
    } else if (o->state == 9) {
        o->state = 0;
        return 0;
    } else {
        s32 a;

        o->state = 9;
        o->wait = frames;
        a = 180 - (s32)(o->model->ang[1] * 360.0 / 65536.0);
        r2 = syRand() % 180 - 89;
        o->turnStep = a - r2;
    }
    dist = range;
    FieldPolarOffset(dist, 90.0f, o->turnStep, v);
    m = o->model;
    o->from[0] = m->pos[0] + v[0] * dist;
    o->from[1] = m->pos[1];
    o->from[2] = m->pos[2] + v[2] * dist;
    ChrTenantMoveToward(o, o->from, range, 1);
    return 1;
}

/* walk to a random place nearby */
s32 ChrTenantOpWalkRandomNear(ChrTenantTrack *track, TenantChr *o, s32 range, s32 arg3) {
    f32 v[4];
    f32 unused[4];
    f32 dist = range;
    FieldActorModel *m;
    s32 r;
    s32 r2;

    if (o->state != 0xA) {
        s32 a;

        m = o->model;
        o->state = 0xA;
        o->unk28[0] = 0;
        o->unk28[2] = 0;
        o->vel[1] = o->unk28[1] = (arg3 << 1) + 0x40;
        a = 180 - (s32)(m->ang[1] * 360.0 / 65536.0);
        r2 = syRand() % 90 - 44;
        o->turnStep = a - r2;
        o->flags = (o->flags & 0xFBFF) | 0x2000;
    } else {
        o->flags |= 0x400;
    }
    FieldPolarOffset(dist, 90.0f, o->turnStep, v);
    o->from[0] = o->model->pos[0] + v[0] * dist;
    o->from[1] = 0;
    o->from[2] = o->model->pos[2] + v[2] * dist;
    ChrTenantMoveToward(o, o->from, dist, 1);
    if (dist == 1.0f || dist == 0.0f) {
        o->vel[2] = o->vel[0] = 0.1f;
    }
    if (r == 0) {
        o->state = 0;
        o->flags = (o->flags & 0xDFFF) | 0x400;
        o->wait = 0;
        o->aiFlags &= 0xFFFD;
    }
    return r;
}

/* walk to where the leader is */
s32 ChrTenantOpWalkToLeader(ChrTenantTrack *track, TenantChr *o, s32 arg2, s32 frames) {
    FieldActorModel *m;

    if (o->wait > 0) {
        o->wait--;
    } else if (o->state == 11) {
        o->state = 0;
        return 0;
    } else {
        o->state = 11;
        o->wait = frames;
    }
    m = PartyMemberGet(gPartyCount - 1)->model;
    o->from[0] = m->pos[0];
    o->from[1] = m->pos[1];
    o->from[2] = m->pos[2];
    o->turnStep = o->dir * 360.0 / 65536.0;
    return ChrTenantMoveToward(o, o->from, arg2, 1);
}

/* walk to the leader, staying in the area */
s32 ChrTenantOpWalkToLeaderLocal(ChrTenantTrack *track, TenantChr *o, s32 arg2, s32 frames) {
    FieldActorModel *m;
    f32 pos[3];

    if (o->wait > 0) {
        o->wait--;
    } else if (o->state == 123) {
        o->state = 0;
        return 0;
    } else {
        o->state = 123;
        o->wait = frames;
    }
    m = PartyMemberGet(0)->model;
    pos[0] = m->pos[0];
    pos[1] = m->pos[1];
    pos[2] = m->pos[2];
    o->turnStep = o->dir * 360.0 / 65536.0;
    return ChrTenantMoveToward(o, pos, arg2, 1);
}

/* walk away from the leader */
s32 ChrTenantOpFleeLeader(ChrTenantTrack *track, TenantChr *o, s32 arg2, s32 frames) {
    FieldActorModel *m;
    f32 unused[3];

    if (o->wait > 0) {
        o->wait--;
    } else if (o->state == 12) {
        o->state = 0;
        return 0;
    } else {
        o->state = 12;
        o->wait = frames;
    }
    m = PartyMemberGet(0)->model;
    o->from[0] = m->pos[0];
    o->from[1] = m->pos[1];
    o->from[2] = m->pos[2];
    o->turnStep = o->dir * 360.0 / 65536.0;
    return ChrTenantMoveToward(o, o->from, arg2, -1);
}

/* stop noticing the leader */
s32 ChrTenantOpSenseOff(ChrTenantTrack *track, TenantChr *o) {
    if (o->record != 0) {
        o->record->senses &= 0xFE;
        o->record->senses &= 0xFB;
        return 0;
    }
}
