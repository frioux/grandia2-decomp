/*
 * A guest character that follows the party: flying off, perching and being
 * attached to someone.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "field_gph.h"

typedef struct {
    u8 pad0[8];
    f32 x, y, z;
    u8 pad14[0x34];
    f32 dx, dy, dz;
} Mover;

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8 pad14[0x34];
    f32 unk48;
    f32 unk4C;
    f32 unk50;
} S226A10_arg0;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 unk20;
    s32 model;
} Actor;

typedef struct {
    u8 pad0[8];
    Vec position;
} Model;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 unk20;
    Model *model;
} Actor2;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Motion2;

typedef struct {
    u8 pad0[0x8];
    u16 unk8;
} S227FE0_temp_v0;

typedef struct {
    u8 pad0[0x8];
    u16 unk8;
} S228030_temp_v0;

extern ChrMotion *ChrModelGetMotion(void *, s16);
extern s32 gFieldEntryBackHeading;
extern s32 gFldGuestFlyStep;
extern void *PartyMemberGet(s32);
extern void *PartyGetMemberById(s32);
extern void VecRotateY(Vec *, s32);
extern void FldObjMoveToDirect(void *, Vec *, s32, f32);

s32 GuestTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirGuest(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirGuest(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirGuest(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirGuest(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirGuest(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirGuest(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointGuest(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointGuest(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWGuest(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleGuest(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidGuest(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddGuest(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubGuest(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulGuest(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Guest(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyGuest(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterGuest(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeGuest(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossGuest(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotGuest(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisGuest(f32 *in, f32 *out) {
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

void ObjMoveToGuest(Mover *m, f32 *pos) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];
    m->dx = x - m->x;
    m->dy = y - m->y;
    m->dz = z - m->z;
    m->x = x;
    m->y = y;
    m->z = z;
}

void ObjMoveToXYZGuest(S226A10_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 temp_f1;
    f32 new_var; /* matching quirk */
    f32 temp_f2;
    temp_f1 = fparg0 - (arg0->unk8);
    new_var = arg0->unkC;
    temp_f2 = arg0->unk10;
    arg0->unk50 = (f32) (fparg2 - temp_f2);
    arg0->unk8 = fparg0;
    arg0->unk48 = temp_f1;
    arg0->unk4C = (f32) (fparg1 - new_var);
    arg0->unkC = fparg1;
    arg0->unk10 = fparg2;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationGuest(FieldObj *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjSetRotationXYZGuest(FieldObj *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleGuest(FieldObj *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleGuest(FieldObj *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZGuest(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionGuest(FieldObj *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZGuest(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationGuest(FieldObj *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetRotationXYZGuest(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleGuest(FieldObj *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleGuest(FieldObj *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZGuest(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateGuest(FieldObj *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZGuest(FieldObj *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitGuest(FieldObj *object, f32 *center, f32 *degrees) {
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

void ObjScaleByGuest(FieldObj *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZGuest(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetAlphaGuest(FieldObj2 *object, s8 alpha) {
    object->alpha = alpha;
}

void ChrObjGetAlphaGuest(FieldObj2 *object, s32 *alpha) {
    *alpha = object->alpha;
}

void ChrObjSetPositionGuest(FieldObj2 *object, f32 *pos) {
    object->pos[0] = pos[0];
    object->pos[1] = pos[1];
    object->pos[2] = pos[2];
}

void ChrObjSetPositionXYZGuest(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ChrObjSetRotationGuest(FieldObj2 *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ChrObjSetRotationXYZGuest(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ChrObjSetAngleGuest(FieldObj2 *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ChrObjSetScaleGuest(FieldObj2 *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ChrObjSetScaleXYZGuest(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ChrObjGetPositionGuest(FieldObj2 *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ChrObjGetPositionXYZGuest(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ChrObjGetRotationGuest(FieldObj2 *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetRotationXYZGuest(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetAngleGuest(FieldObj2 *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ChrObjGetScaleGuest(FieldObj2 *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ChrObjGetScaleXYZGuest(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ChrObjTranslateGuest(FieldObj2 *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ChrObjTranslateXYZGuest(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ChrObjOrbitGuest(FieldObj2 *object, f32 *center, f32 *degrees) {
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

void ChrObjScaleByGuest(FieldObj2 *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ChrObjScaleByXYZGuest(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetMotionGuest(FieldObj2 *object, s16 motion, f32 frame) {
    object->motion = motion;
    object->frame = frame;
}

void ChrObjSetMotionNumberGuest(FieldObj2 *object, s16 motion) {
    object->motion = motion;
}

f32 ChrObjGetMotionFrameGuest(FieldObj2 *object) {
    return object->frame;
}

void ChrObjSetMotionFrameGuest(FieldObj2 *object, f32 frame) {
    object->frame = frame;
}

/* holds the motion on its last frame */
void ChrObjMotionHoldEndGuest(FieldObj2 *object) {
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

f32 ChrObjMotionLastFrameGuest(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ChrObjSetFlagsGuest(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->flags |= flags;
    } else {
        object->flags &= ~flags;
    }
}

void ChrObjSetFlags2Guest(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->motion |= flags;
    } else {
        object->motion &= ~flags;
    }
}

s32 GuestFlyOffStep(Vec *from, s32 unused, s32 step) {
    Actor *leader;
    Actor *actor;
    s32 model;
    Vec pos;
    Vec offset;

    leader = PartyMemberGet(0);
    actor = PartyGetMemberById(9);
    model = actor->model;
    if (gFldGuestFlyStep == 0) {
        actor->flags |= 0x40;
        ChrObjSetFlagsGuest(model, 0x1C00, 1);
        ChrObjSetFlagsGuest(model, 0x300, 0);
        ChrObjSetMotionNumberGuest(model, 2);
    }
    pos.x = 36.601f;
    pos.y = 123.990005f;
    pos.z = -9.122f;
    VecRotateY(&pos, leader->unk20);
    pos.x += from->x;
    pos.y += from->y;
    pos.z += from->z;
    if (step == 6) {
        ChrObjSetMotionNumberGuest(model, 4);
    }
    if (step > 20) {
        offset.x = (step - 20) * 8 + 70;
        offset.y = (step - 20) * 15 + 160;
        offset.z = (step - 20) * 18 + 200;
        VecRotateY(&offset, gFieldEntryBackHeading);
        pos.x += offset.x;
        pos.y += offset.y;
        pos.z += offset.z;
        FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
    } else if (step > 10) {
        offset.x = (step - 10) * 4 + 30;
        offset.y = (step - 10) * 10 + 60;
        offset.z = (step - 10) * 12 + 80;
        VecRotateY(&offset, gFieldEntryBackHeading);
        pos.x += offset.x;
        pos.y += offset.y;
        pos.z += offset.z;
        FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
    } else if (step > 0) {
        offset.x = step * 3;
        offset.y = step * 6;
        offset.z = step * 8;
        VecRotateY(&offset, gFieldEntryBackHeading);
        pos.x += offset.x;
        pos.y += offset.y;
        pos.z += offset.z;
        FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
    } else {
        actor->flags &= ~0x40;
        ChrObjSetFlagsGuest(model, 0x400, 0);
    }
    gFldGuestFlyStep = step;
    return 0;
}

void GuestPerchStep(s32 step) {
    Actor2 *leader = PartyMemberGet(0);
    Actor2 *actor = PartyGetMemberById(9);
    Motion2 *motion = (Motion2 *)actor->model;
    Vec pos;

    if (step == 0) {
        motion->unk18 = 0;
        actor->flags |= 0x40;
        ChrObjSetFlagsGuest(motion, 0x1C00, 1);
        ChrObjSetFlagsGuest(motion, 0x300, 0);
        ChrObjSetMotionFrameGuest(motion, 0.0f);
    }
    if (step < 13) {
        actor->unk20 = leader->unk20;
        pos.x = 36.601f;
        pos.y = 133.99f;
        pos.z = -9.122f;
        VecRotateY(&pos, leader->unk20);
        pos.x += leader->model->position.x;
        pos.y += leader->model->position.y;
        pos.z += leader->model->position.z;
        ObjMoveToGuest(motion, &pos);
        ChrObjSetMotionNumberGuest(motion, 5);
    } else {
        pos.x = 36.601f;
        pos.y = (step - 13) * 18 + 133.99f + 40.0f;
        pos.z = (step - 6) * 30 + -9.122f;
        VecRotateY(&pos, leader->unk20);
        pos.x += leader->model->position.x;
        pos.y += leader->model->position.y;
        pos.z += leader->model->position.z;
        FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
        ChrObjSetMotionNumberGuest(motion, 3);
    }
}

void GuestPerchEnd(void) {
    S227FE0_temp_v0 *temp_v0;

    temp_v0 = PartyGetMemberById(9);
    temp_v0->unk8 = (u16) (temp_v0->unk8 & 0xFFBF);
}

void GuestAttachStep(void) {
    volatile unsigned int pad;
    PartyMemberGet(0);
    PartyGetMemberById(8);
    asm("");
}

void GuestAttachEnd(void) {
    S228030_temp_v0 *temp_v0;

    temp_v0 = PartyGetMemberById(8);
    temp_v0->unk8 = (u16) (temp_v0->unk8 & 0xFFBF);
}
