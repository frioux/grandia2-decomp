/* Area triggers: the boxes that start events, with this file's helpers. */
#include "common.h"
#include "field_parts.h"
#include "field_vec.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "field_gph.h"
#include "field_evtarea.h"
#include "field_party.h"
#include "field_pad.h"

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

void MtxPushMatrix(s32 matrix);
extern s32 gBoxPushState;
extern s32 gBoxPushFrame;
extern FieldActorModel *gBoxPushModel;
extern f32 gBoxPushMoved;
extern s32 gBoxPushHeading;
extern f32 gAreaBoxSideNormalX;
extern f32 gAreaBoxSideNormalY;
extern f32 gAreaBoxSideNormalZ;
extern f32 gAreaBoxSideExtent;
extern EvtArea *gAreaTriggerArea;
typedef f32 Corner[4];
extern Corner *gFieldWorkBuffer;
extern Corner gAreaTriggerBoxCornersSphere[8]; /* the unit box's corners, once for each test */
extern Corner gAreaTriggerBoxCorners[8];
extern Corner gEvtAreaBoxCorners[8];
extern void MtxTranslate(f32 x, f32 y, f32 z);
extern void MtxRotateVec(s32 *rot);
extern void MtxScaleV(f32 *scale);
extern void MapHtaHitArea(f32 *point, void *arg1, EvtArea *thing, f32 radius);

extern s32 AreaBoxCornersHit(f32 *at, EvtArea *box);
extern s32 AreaTriggerBoxTestSphere(f32 *at, EvtArea *box);
extern s32 FldDirXZToAngle(f32 x, f32 z);
extern s32 FldObjMoveVelocity(FieldActor *o, f32 *v, s32 arg2, f32 arg3);
extern s32 ChrMotIsEnd(FieldActorModel *model);
extern s32 SndPlayAt(s32 voice, s32 id, f32 *pos);
extern f32 gEvtAreaBoxNormals[6][4];
extern void MtxTranslateVec(f32 *v);
extern void MtxRotateVec(s32 *rot);

f32 AreaTriggerBoxDistance(f32 *at, EvtArea *area, f32 reach);
s32 AreaTriggerBoxFacing(f32 *at, EvtArea *area, f32 reach);
s32 AreaTriggerBoxInsideAreas(f32 *at, EvtArea *area);

/* the bytes an area command of this type takes */
s32 AreaTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirArea(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirArea(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirArea(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirArea(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWArea(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleArea(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidArea(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Area(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyArea(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterArea(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeArea(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossArea(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotArea(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisArea(f32 *in, f32 *out) {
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

void ObjMoveToArea(FieldMover *m, f32 *pos) {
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

void ObjMoveToXYZArea(FieldMover *m, f32 x, f32 y, f32 z) {
    m->moved.x = x - m->pos.x;
    m->moved.y = y - m->pos.y;
    m->moved.z = z - m->pos.z;
    m->pos.x = x;
    m->pos.y = y;
    m->pos.z = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationArea(FieldObj *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

/* The same from three values. */
void ObjSetRotationXYZArea(FieldObj *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleArea(FieldObj *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleArea(FieldObj *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZArea(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionArea(FieldObj *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZArea(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationArea(FieldObj *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZArea(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleArea(FieldObj *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleArea(FieldObj *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZArea(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateArea(FieldObj *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZArea(FieldObj *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitArea(FieldObj *object, f32 *center, f32 *degrees) {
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

void ObjScaleByArea(FieldObj *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZArea(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ObjSetAlphaAreaModel(FieldObj2 *object, s8 alpha) {
    object->alpha = alpha;
}

void ObjGetAlphaAreaModel(FieldObj2 *object, s32 *alpha) {
    *alpha = object->alpha;
}

void ObjSetPositionAreaModel(FieldObj2 *object, f32 *pos) {
    object->pos[0] = pos[0];
    object->pos[1] = pos[1];
    object->pos[2] = pos[2];
}

void ObjSetPositionXYZAreaModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationAreaModel(FieldObj2 *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

/* The same from three values. */
void ObjSetRotationXYZAreaModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleAreaModel(FieldObj2 *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleAreaModel(FieldObj2 *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZAreaModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionAreaModel(FieldObj2 *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZAreaModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationAreaModel(FieldObj2 *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZAreaModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleAreaModel(FieldObj2 *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleAreaModel(FieldObj2 *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZAreaModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateAreaModel(FieldObj2 *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZAreaModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitAreaModel(FieldObj2 *object, f32 *center, f32 *degrees) {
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

void ObjScaleByAreaModel(FieldObj2 *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZAreaModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ObjSetMotionAreaModel(FieldObj2 *object, s16 motion, f32 frame) {
    object->motion = motion;
    object->frame = frame;
}

void ObjSetMotionNumberAreaModel(FieldObj2 *object, s16 motion) {
    object->motion = motion;
}

f32 ObjGetMotionFrameAreaModel(FieldObj2 *object) {
    return object->frame;
}

void ObjSetMotionFrameAreaModel(FieldObj2 *object, f32 frame) {
    object->frame = frame;
}

/* holds the motion on its last frame */
void ObjMotionHoldEndAreaModel(FieldObj2 *object) {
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

f32 ObjMotionLastFrameAreaModel(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ObjSetFlagsAreaModel(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->flags |= flags;
        return;
    }
    object->flags &= ~flags;
}

void ObjSetMotionFlagsAreaModel(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->motion |= flags;
        return;
    }
    object->motion &= ~flags;
}

/* pushing and pulling a box - asked for, taking hold, moving it, letting go */
void AreaTriggerUpdate(FieldActor *o) {
    f32 v[4];
    f32 p[4];
    f32 unused[4];
    f32 best;
    f32 d;
    f32 len; /* to the box, then of the step */
    EvtArea *t;
    EvtArea *found;
    FieldActorModel *m;
    s32 i;
    s32 n; /* the buttons pressed, then the n */

    switch (gBoxPushState) {
    case 0:
        best = 50.0f;
        n = gFieldPad->pressed;
        if (!(n & PAD_A)) {
            break;
        }
        found = 0;
        for (i = 0; (t = EvtAreaGet(i)) != 0; i++) {
            if (t->target == 2 && t->link != 0) {
                gBoxPushModel = (FieldActorModel *)t->link;
                if (((FieldActorModel *)t->link)->attr & 0x20) {
                    p[0] = o->model->pos[0];
                    p[1] = o->model->pos[1] + 90.0f;
                    p[2] = o->model->pos[2];
                    len = AreaTriggerBoxDistance(p, t, 50.0f);
                    if (len != 0.0f && len < best) {
                        best = len;
                        found = t;
                    }
                }
            }
        }
        gBoxPushMoved = 0.0f;
        gBoxPushModel = 0;
        if (found != 0) {
            gBoxPushModel = (FieldActorModel *)found->link;
        }
        if (gBoxPushModel == 0) {
            break;
        }
        p[0] = o->model->pos[0];
        p[1] = o->model->pos[1] + 90.0f;
        p[2] = o->model->pos[2];
        if (AreaTriggerBoxFacing(p, found, 50.0f) == 0) {
            break;
        }
        o->direction = gBoxPushHeading = FldDirXZToAngle(gAreaBoxSideNormalX, gAreaBoxSideNormalZ);
        gAreaTriggerArea = found;
        p[0] = gAreaBoxSideNormalX * 10.0f;
        p[1] = 0.0f;
        p[2] = gAreaBoxSideNormalZ * 10.0f;
        if (AreaBoxCornersHit(p, found) != 0) {
            break;
        }
        o->mode = 5;
        gBoxPushState++;
        gBoxPushFrame = 0;
    case 1:
        if (gBoxPushFrame == 0) {
            m = o->model;
            m->attr |= 0x1000;
            m->attr &= ~0x800;
            m->frame = 0.0f;
            o->attr |= 0x40;
            o->attr &= ~0x80;
            v[0] = -gAreaBoxSideNormalX * 2.0f;
            v[1] = gAreaBoxSideNormalY * 2.0f;
            v[2] = -gAreaBoxSideNormalZ * 2.0f;
            m->motion = 0xB;
            FldObjMoveVelocity(o, v, 0, 10.0f);
            o->direction = gBoxPushHeading;
            o->vector[0] = 0.0f;
            o->vector[1] = 0.0f;
            o->vector[2] = 0.0f;
        }
        o->direction = gBoxPushHeading;
        if (ChrMotIsEnd(o->model) != 0) {
            gBoxPushFrame = 0;
            gBoxPushState++;
            break;
        }
        gBoxPushFrame++;
        break;
    case 2:
        o->direction = gBoxPushHeading;
        o->model->motion = 0xC;
        o->model->attr |= 0x800;
        if (o->model->frame == 46.0f) {
            n = SndAlloc(0xD0D);
            if (n >= 0) {
                SndPlayAt(n, 0xD0D, o->model->pos);
            }
        }
        if (o->model->frame > 46.0f && o->model->frame < 90.0f) {
            d = 3.0f;
            if (gAreaBoxSideExtent - gBoxPushMoved < d) {
                d = gAreaBoxSideExtent - gBoxPushMoved;
            }
            p[0] = gAreaBoxSideNormalX * d;
            p[1] = 0.0f;
            p[2] = gAreaBoxSideNormalZ * d;
            if (AreaTriggerBoxInsideAreas(p, gAreaTriggerArea) != 0) {
                AreaTriggerBoxTestSphere(p, gAreaTriggerArea);
                if (__builtin_fabsf(p[0]) + __builtin_fabsf(p[2]) > 0.001f) {
                    f32 x;
                    f32 z;

                    len = sqrtf(p[0] * p[0] + p[2] * p[2]);
                    x = gAreaBoxSideNormalX * len;
                    z = gAreaBoxSideNormalZ * len;
                    o->vector[0] = x;
                    o->vector[2] = z;
                    gBoxPushModel->pos[0] += x;
                    gBoxPushModel->pos[2] += z;
                    gBoxPushModel->delta[0] = x;
                    gBoxPushModel->delta[2] = z;
                    gBoxPushMoved += d;
                    if (gBoxPushMoved >= gAreaBoxSideExtent) {
                        gBoxPushState = 3;
                        gBoxPushFrame = 0;
                    }
                } else {
                    gBoxPushState = 3;
                    gBoxPushFrame = 0;
                }
            } else {
                gBoxPushState = 3;
                gBoxPushFrame = 0;
            }
        } else {
            o->vector[0] = 0.0f;
            o->vector[1] = 0.0f;
            o->vector[2] = 0.0f;
        }
        break;
    case 3:
        if (gBoxPushFrame == 0) {
            o->model->motion = 0xD;
            o->model->attr &= ~0x800;
            o->model->frame = 0.0f;
        }
        o->direction = gBoxPushHeading;
        o->vector[0] = 0.0f;
        o->vector[1] = 0.0f;
        o->vector[2] = 0.0f;
        if (ChrMotIsEnd(o->model) != 0) {
            o->attr |= 0x80;
            gBoxPushState = 0;
            gBoxPushFrame = 0;
            o->model->attr |= 0x800;
            o->mode = 0;
            o->attr &= ~0x40;
        }
        gBoxPushFrame++;
        break;
    }
}

/* how far `at` is in front of the one side of the box it is near (from 40 behind it to `reach`); 1 when it is near none, 0 when farther or near two */
f32 AreaTriggerBoxDistance(f32 *at, EvtArea *area, f32 reach) {
    f32 py;
    f32 v[4];
    f32 w[4];
    f32 c[4];
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 px;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 pz;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 d;
    f32 *p;
    f32 unused[4]; /* the frame has room for one more vector */
    s32 flags = (s8) area->flags;
    s32 i;
    s32 hits;
    s32 turned;
    f32 r = 1.0f;

    turned = 1;
    if (!(flags & 4)) {
        turned = 0;
    }
    ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
    x = area->pos[0];
    y = area->pos[1];
    z = area->pos[2];
    if (area->link != 0) {
        x += area->link->pos[0];
        y += area->link->pos[1];
        z += area->link->pos[2];
    }
    sz = 1.0f;
    sy = 1.0f;
    sx = 1.0f;
    if (flags & 8) {
        sx = area->scale[0];
        sy = area->scale[1];
        sz = area->scale[2];
    }
    hits = 0;
    for (i = 0; i < 6; i++) {
        ex = area->shapeData.box[0] * 0.5f * sx;
        ey = area->shapeData.box[1] * 0.5f * sy;
        ez = area->shapeData.box[2] * 0.5f * sz;
        p = gEvtAreaBoxNormals[i];
        nx = *p++;
        ny = *p++;
        nz = *p++;
        ex *= nx;
        ey *= ny;
        ez *= nz;
        if (turned) {
            px = area->ofs[0];
            py = area->ofs[1];
            pz = area->ofs[2];
            ex += px;
            ey += py;
            ez += pz;
            v[0] = nx;
            v[1] = ny;
            v[2] = nz;
            p = w;
            *p++ = ex;
            *p++ = ey;
            *p++ = ez;
            *p = 1.0f;
            p = c;
            *p++ = x;
            *p++ = y;
            *p++ = z;
            *p = 1.0f;
            v[3] = 0;
            njUnitMatrix(0);
            MtxTranslateVec(c);
            MtxRotateVec(area->rot);
            MtxTransformFull((FieldVec4 *)v, (FieldVec4 *)v);
            MtxTransformFull((FieldVec4 *)w, (FieldVec4 *)w);
            px = w[0];
            py = w[1];
            pz = w[2];
            nx = v[0];
            ny = v[1];
            nz = v[2];
        } else {
            px = ex + x;
            py = ey + y;
            pz = ez + z;
        }
        p = at;
        ex = *p++;
        ey = *p++;
        ez = *p++;
        ex -= px;
        ey -= py;
        ez -= pz;
        d = ex * nx + ey * ny + ez * nz;
        if (d < -40.0f) {
            continue;
        }
        if (reach < d) {
            r = 0.0f;
            break;
        }
        if (++hits >= 2) {
            r = 0.0f;
            break;
        }
        r = d;
    }
    njPopMatrixEx();
    return r;
}

/* whether `at` is within `reach` of one side of the box at most; the normal and half extent of that side go to gAreaBoxSideNormalX on */
s32 AreaTriggerBoxFacing(f32 *at, EvtArea *area, f32 reach) {
    f32 v[4];
    f32 w[4];
    f32 c[4];
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 py;
    f32 px;
    f32 pz;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 d;
    f32 *p;
    f32 unused[4]; /* the frame has room for one more vector */
    f32 *size;
    s32 flags = (s8) area->flags;
    s32 i;
    s32 hits;
    s32 turned;
    s32 r = 1;

    if (flags & 4) {
        turned = 1;
    } else {
        turned = 0;
    }
    ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
    x = area->pos[0];
    y = area->pos[1];
    z = area->pos[2];
    if (area->link != 0) {
        x += area->link->pos[0];
        y += area->link->pos[1];
        z += area->link->pos[2];
    }
    sx = sy = sz = 1.0f;
    if (flags & 8) {
        sx = area->scale[0];
        sy = area->scale[1];
        sz = area->scale[2];
    }
    hits = 0;
    for (i = 0; i < 6; i++) {
        f32 *edge;

        size = area->shapeData.box;
        ex = *size++;
        ey = *size++;
        ez = *size++;
        size = area->shapeData.box;
        ex *= 0.5f;
        ey *= 0.5f;
        ez *= 0.5f;
        ex *= sx;
        ey *= sy;
        ez *= sz;
        p = gEvtAreaBoxNormals[i];
        nx = *p++;
        ny = *p++;
        nz = *p++;
        ex *= nx;
        ey *= ny;
        ez *= nz;
        if (turned) {
            px = area->ofs[0];
            py = area->ofs[1];
            pz = area->ofs[2];
            ex += px;
            ey += py;
            ez += pz;
            v[0] = nx;
            v[1] = ny;
            v[2] = nz;
            p = w;
            *p++ = ex;
            *p++ = ey;
            *p++ = ez;
            *p = 1.0f;
            p = c;
            *p++ = x;
            *p++ = y;
            *p++ = z;
            *p = 1.0f;
            v[3] = 0;
            njUnitMatrix(0);
            MtxTranslateVec(c);
            MtxRotateVec(area->rot);
            MtxTransformFull((FieldVec4 *)v, (FieldVec4 *)v);
            MtxTransformFull((FieldVec4 *)w, (FieldVec4 *)w);
            px = w[0];
            py = w[1];
            pz = w[2];
            nx = v[0];
            ny = v[1];
            nz = v[2];
        } else {
            px = ex + x;
            py = ey + y;
            pz = ez + z;
        }
        p = at;
        ex = *p++;
        ey = *p++;
        ez = *p++;
        ex -= px;
        ey -= py;
        ez -= pz;
        d = ex * nx + ey * ny + ez * nz;
        if (d < 0.0f) {
            continue;
        }
        if (reach < d) {
            r = 0;
            break;
        }
        hits++;
        if (hits >= 2) {
            r = 0;
            break;
        }
        edge = size + (i >> 1);
        gAreaBoxSideExtent = *edge;
        gAreaBoxSideNormalX = -nx;
        gAreaBoxSideNormalY = ny;
        gAreaBoxSideNormalZ = -nz;
    }
    njPopMatrixEx();
    return r;
}

/* pushes the chosen box's shrunk corners, as spheres, out of the areas of
 * target 2 */
s32 AreaTriggerBoxTestSphere(f32 *at, EvtArea *area) {
    f32 v[4];
    Corner *points = gFieldWorkBuffer;
    s32 flag = (s8) area->flags;
    f32 *out = points[0];
    s32 turned;
    f32 *p;
    f32 *q;
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
    s32 i;
    s32 j;
    s32 n;
    s32 k;

    ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
    njUnitMatrix(0);
    turned = 0;
    if (flag & 4) {
        turned = 1;
    }
    x = area->pos[0];
    y = area->pos[1];
    z = area->pos[2];
    if (area->link != 0) {
        x += area->link->pos[0];
        y += area->link->pos[1];
        z += area->link->pos[2];
    }
    MtxTranslate(x, y, z);
    if (turned) {
        MtxRotateVec(area->rot);
    }
    MtxScaleV(area->scale);
    sx = area->shapeData.box[0] * 0.5f - 20.0f;
    sy = area->shapeData.box[1] * 0.5f - 20.0f;
    sz = area->shapeData.box[2] * 0.5f - 20.0f;
    for (i = 0; i < 8; i++, out += 4) {
        p = gAreaTriggerBoxCornersSphere[i];
        /* w is set twice, here and below; the compiler drops this one. */
        v[3] = 1.0f;
        v[0] = *p++;
        v[1] = *p++;
        v[2] = *p++;
        v[3] = 1.0f;
        v[0] *= sx;
        v[1] *= sy;
        v[2] *= sz;
        if (turned) {
            p = area->ofs;
            v[0] += *p++;
            v[1] += *p++;
            v[2] += *p++;
        }
        MtxTransformFull((FieldVec4 *)v, (FieldVec4 *)out);
    }
    n = EvtAreaGetCount();
    out = points[0];
    for (i = 0; i < 8; i++) {
        for (j = 0; j < n; j++) {
            area = EvtAreaGet(j);
            if (area->target == 2 && area != gAreaTriggerArea) {
                MapHtaHitArea(out, at, area, 18.0f);
            }
        }
        out += 4;
    }
    njPopMatrixEx();
    return 0;
}

/* whether any corner of the box, moved by `at` and shrunk, is in an area of
 * target 2 */
s32 AreaBoxCornersHit(f32 *at, EvtArea *area) {
    f32 v[4];
    Corner *points = gFieldWorkBuffer;
    s32 flag;
    f32 *out = points[0];
    s32 turned;
    f32 *p;
    f32 *q;
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
    s32 i;
    s32 j;
    s32 n;
    s32 hit;

    flag = (s8) area->flags;
    ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
    njUnitMatrix(0);
    turned = 0;
    if (flag & 4) {
        turned = 1;
    }
    x = area->pos[0];
    y = area->pos[1];
    z = area->pos[2];
    if (area->link != 0) {
        x += area->link->pos[0];
        y += area->link->pos[1];
        z += area->link->pos[2];
    }
    p = at;
    x += *p++;
    MtxTranslate(x, y + p[0], z + p[1]);
    if (turned) {
        MtxRotateVec(area->rot);
    }
    MtxScaleV(area->scale);
    sx = area->shapeData.box[0] * 0.5f - 20.0f;
    sy = area->shapeData.box[1] * 0.5f - 20.0f;
    sz = area->shapeData.box[2] * 0.5f - 20.0f;
    for (i = 0; i < 8; i++) {
        q = gAreaTriggerBoxCorners[i];
        /* w is set twice, here and below; the compiler drops this one. */
        v[3] = 1.0f;
        v[0] = *q++;
        v[1] = *q++;
        v[2] = *q++;
        v[3] = 1.0f;
        v[0] *= sx;
        v[1] *= sy;
        v[2] *= sz;
        if (turned) {
            q = area->ofs;
            v[0] += *q++;
            v[1] += *q++;
            v[2] += *q++;
        }
        MtxTransformFull((FieldVec4 *)v, (FieldVec4 *)out);
        out += 4;
    }
    n = EvtAreaGetCount();
    hit = 0;
    p = points[0];
    for (i = 0; i < 8; i++) {
        for (j = 0; j < n; j++) {
            area = EvtAreaGet(j);
                if (area->target == 2 && area != gAreaTriggerArea) {
                    if (EvtAreaHitTest(p, area, 18.0f) != 0) {
                        hit = 1;
                        break;
                    }
                }
        }
        p += 4;
    }
    njPopMatrixEx();
    return hit;
}

/* whether all eight corners of the box, moved by `at`, lie in areas of target 5 */
s32 AreaTriggerBoxInsideAreas(f32 *at, EvtArea *area) {
    f32 v[4];
    Corner *points = gFieldWorkBuffer;
    s32 flag = (s8) area->flags;
    f32 *out = points[0];
    s32 turned;
    f32 *p;
    f32 *q;
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
    s32 i;
    s32 j;
    s32 n;
    s32 inside;

    ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
    njUnitMatrix(0);
    turned = 0;
    if (flag & 4) {
        turned = 1;
    }
    x = area->pos[0];
    y = area->pos[1];
    z = area->pos[2];
    if (area->link != 0) {
        x += area->link->pos[0];
        y += area->link->pos[1];
        z += area->link->pos[2];
    }
    p = at;
    MtxTranslate(x + *p++, y + p[0], z + p[1]);
    if (turned) {
        MtxRotateVec(area->rot);
    }
    MtxScaleV(area->scale);
    sx = area->shapeData.box[0];
    sy = area->shapeData.box[1];
    sz = area->shapeData.box[2];
    sx *= 0.5f;
    sy *= 0.5f;
    sz *= 0.5f;
    for (i = 0; i < 8; i++) {
        q = gEvtAreaBoxCorners[i];
        v[0] = *q++;
        v[1] = *q++;
        v[2] = *q++;
        v[3] = 1.0f;
        v[0] *= sx;
        v[1] *= sy;
        v[2] *= sz;
        if (turned) {
            q = area->ofs;
            v[0] += *q++;
            v[1] += *q++;
            v[2] += *q++;
        }
        MtxTransformFull((FieldVec4 *)v, (FieldVec4 *)out);
        out += 4;
    }
    n = EvtAreaGetCount();
    inside = 0;
    p = points[0];
    for (i = 0; i < 8; i++) {
        for (j = 0; j < n; j++) {
            area = EvtAreaGet(j);

            if (area->target == 5 && area != gAreaTriggerArea) {
                if (EvtAreaHitTest(p, area, 0.0f) != 0) {
                    inside++;
                    break;
                }
            }
        }
        p += 4;
    }
    njPopMatrixEx();
    return inside == 8;
}
