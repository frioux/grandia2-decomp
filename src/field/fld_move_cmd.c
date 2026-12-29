/* Move commands: this file's vector and object helpers, and the command pool. */
#pragma oldas
#include "common.h"
#include "field_obj.h"
#include "field_msg.h"
#include "field_vec.h"
#include "slots.h"
#include "field_gph.h"
#include "field_movecmd.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 unk0[0x8];
    Vec position;
    u8 unk14[0x34];
    Vec delta;
} Mover;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

void MtxPushMatrix(s32 matrix);
void MtxTransformFull(Vec4 *out, Vec4 *in);
extern Motion *ChrModelGetMotion(Animated *, s16);
extern FldMoveCmdPool *FieldStaticAlloc32(s32);
extern FldMoveCmdPool *fldMoveCmdPool;
extern FldMoveCmd *fldMoveCmdGlobalList;
extern s32 gFieldTalkActor;

s32 MoveCmdTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirMoveCmd(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirMoveCmd(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirMoveCmd(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirMoveCmd(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterDirMoveCmd(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirMoveCmd(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecAddPointMoveCmd(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

/* 1 / sqrt */
void VecSubPointMoveCmd(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

/* 1 / sqrt */
void VecSwapXWMoveCmd(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleMoveCmd(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecMidMoveCmd(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

/* 1 / sqrt */
void VecAddMoveCmd(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

/* 1 / sqrt */
void VecSubMoveCmd(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

/* 1 / sqrt */
void VecMulMoveCmd(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3MoveCmd(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecCopyMoveCmd(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterMoveCmd(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeMoveCmd(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecCrossMoveCmd(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotMoveCmd(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisMoveCmd(f32 *in, f32 *out) {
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

static inline void MoveTo(Mover *mover, f32 x, f32 y, f32 z) {
    mover->delta.x = x - mover->position.x;
    mover->delta.y = y - mover->position.y;
    mover->position.x = x;
    mover->delta.z = z - mover->position.z;
    mover->position.y = y;
    mover->position.z = z;
}

void ObjMoveToVecMoveCmd(Mover *mover, Vec *to) {
    MoveTo(mover, to->x, to->y, to->z);
}

void NodeSetPosDeltaXYZCond(FieldObjMoved *node, f32 x, f32 y, f32 z) {
    node->delta[0] = x - node->pos[0];
    node->delta[1] = y - node->pos[1];
    node->delta[2] = z - node->pos[2];
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationVecMoveCmd(FieldObj *node, f32 *deg) {
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

/* The same from three values. */
void ObjSetRotationXYZVecMoveCmd(FieldObj *node, f32 x, f32 y, f32 z) {
    node->ang[0] = (s32)(x * 65536.0 / 360.0);
    node->ang[1] = (s32)(y * 65536.0 / 360.0);
    node->ang[2] = (s32)(z * 65536.0 / 360.0);
}

void ObjSetAngleMoveCmd(FieldObj *node, s32 *ang) {
    node->ang[0] = ang[0];
    node->ang[1] = ang[1];
    node->ang[2] = ang[2];
}

void ObjSetScaleMoveCmd(FieldObj *node, f32 *scl) {
    node->scl[0] = scl[0];
    node->scl[1] = scl[1];
    node->scl[2] = scl[2];
}

void ObjSetScaleXYZMoveCmd(FieldObj *node, f32 x, f32 y, f32 z) {
    node->scl[0] = x;
    node->scl[1] = y;
    node->scl[2] = z;
}

void ObjGetPositionMoveCmd(FieldObj *node, f32 *pos) {
    pos[0] = node->pos[0];
    pos[1] = node->pos[1];
    pos[2] = node->pos[2];
}

void ObjGetPositionXYZMoveCmd(FieldObj *node, f32 *x, f32 *y, f32 *z) {
    *x = node->pos[0];
    *y = node->pos[1];
    *z = node->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationVecMoveCmd(FieldObj *node, f32 *deg) {
    deg[0] = node->ang[0] * 360.0 / 65536.0;
    deg[1] = node->ang[1] * 360.0 / 65536.0;
    deg[2] = node->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZVecMoveCmd(FieldObj *node, f32 *x, f32 *y, f32 *z) {
    *x = node->ang[0] * 360.0 / 65536.0;
    *y = node->ang[1] * 360.0 / 65536.0;
    *z = node->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleMoveCmd(FieldObj *node, s32 *ang) {
    ang[0] = node->ang[0];
    ang[1] = node->ang[1];
    ang[2] = node->ang[2];
}

void ObjGetScaleMoveCmd(FieldObj *node, f32 *scl) {
    scl[0] = node->scl[0];
    scl[1] = node->scl[1];
    scl[2] = node->scl[2];
}

void ObjGetScaleXYZMoveCmd(FieldObj *node, f32 *x, f32 *y, f32 *z) {
    *x = node->scl[0];
    *y = node->scl[1];
    *z = node->scl[2];
}

void ObjTranslateMoveCmd(FieldObj *node, f32 *move) {
    node->pos[0] += move[0];
    node->pos[1] += move[1];
    node->pos[2] += move[2];
}

void ObjTranslateXYZMoveCmd(FieldObj *node, f32 x, f32 y, f32 z) {
    node->pos[0] += x;
    node->pos[1] += y;
    node->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitVecMoveCmd(FieldObj *node, f32 *center, f32 *deg) {
    Vec4 v;

    v.x = node->pos[0] - center[0];
    v.y = node->pos[1] - center[1];
    v.z = node->pos[2] - center[2];
    v.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(deg[0] * 65536.0 / 360.0), (s32)(deg[1] * 65536.0 / 360.0),
                 (s32)(deg[2] * 65536.0 / 360.0));
    MtxTransformFull(&v, &v);
    node->pos[0] = v.x + center[0];
    node->pos[1] = v.y + center[1];
    node->pos[2] = v.z + center[2];
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

void ObjScaleByMoveCmd(FieldObj *node, f32 *scl) {
    node->scl[0] *= scl[0];
    node->scl[1] *= scl[1];
    node->scl[2] *= scl[2];
}

void ObjScaleByXYZMoveCmd(FieldObj *node, f32 x, f32 y, f32 z) {
    node->scl[0] *= x;
    node->scl[1] *= y;
    node->scl[2] *= z;
}

void ChrObjSetAlphaMoveCmd(u8 *p, s8 value) {
    *(s8 *)(p + 0x36) = value;
}

void ChrObjGetAlphaMoveCmd(FieldObj2 *node, s32 *value) {
    *value = node->alpha;
}

void ChrObjSetPositionMoveCmd(FieldObj2 *node, f32 *pos) {
    node->pos[0] = pos[0];
    node->pos[1] = pos[1];
    node->pos[2] = pos[2];
}

void ChrObjSetPositionXYZMoveCmd(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ChrObjSetRotationVecMoveCmd(FieldObj2 *node, f32 *deg) {
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

/* The same from three values. */
void ChrObjSetRotationXYZVecMoveCmd(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->ang[0] = (s32)(x * 65536.0 / 360.0);
    node->ang[1] = (s32)(y * 65536.0 / 360.0);
    node->ang[2] = (s32)(z * 65536.0 / 360.0);
}

void ChrObjSetAngleMoveCmd(FieldObj2 *node, s32 *ang) {
    node->ang[0] = ang[0];
    node->ang[1] = ang[1];
    node->ang[2] = ang[2];
}

void ChrObjSetScaleMoveCmd(FieldObj2 *node, f32 *scl) {
    node->scl[0] = scl[0];
    node->scl[1] = scl[1];
    node->scl[2] = scl[2];
}

void ChrObjSetScaleXYZMoveCmd(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->scl[0] = x;
    node->scl[1] = y;
    node->scl[2] = z;
}

void ChrObjGetPositionMoveCmd(FieldObj2 *node, f32 *pos) {
    pos[0] = node->pos[0];
    pos[1] = node->pos[1];
    pos[2] = node->pos[2];
}

void ChrObjGetPositionXYZMoveCmd(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->pos[0];
    *y = node->pos[1];
    *z = node->pos[2];
}

/* The node's angles in degrees. */
void ChrObjGetRotationVecMoveCmd(FieldObj2 *node, f32 *deg) {
    deg[0] = node->ang[0] * 360.0 / 65536.0;
    deg[1] = node->ang[1] * 360.0 / 65536.0;
    deg[2] = node->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ChrObjGetRotationXYZVecMoveCmd(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->ang[0] * 360.0 / 65536.0;
    *y = node->ang[1] * 360.0 / 65536.0;
    *z = node->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetAngleMoveCmd(FieldObj2 *node, s32 *ang) {
    ang[0] = node->ang[0];
    ang[1] = node->ang[1];
    ang[2] = node->ang[2];
}

void ChrObjGetScaleMoveCmd(FieldObj2 *node, f32 *scl) {
    scl[0] = node->scl[0];
    scl[1] = node->scl[1];
    scl[2] = node->scl[2];
}

void ChrObjGetScaleXYZMoveCmd(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->scl[0];
    *y = node->scl[1];
    *z = node->scl[2];
}

void ChrObjTranslateMoveCmd(FieldObj2 *node, f32 *move) {
    node->pos[0] += move[0];
    node->pos[1] += move[1];
    node->pos[2] += move[2];
}

void ChrObjTranslateXYZMoveCmd(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->pos[0] += x;
    node->pos[1] += y;
    node->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ChrObjOrbitVecMoveCmd(FieldObj2 *node, f32 *center, f32 *deg) {
    Vec4 v;

    v.x = node->pos[0] - center[0];
    v.y = node->pos[1] - center[1];
    v.z = node->pos[2] - center[2];
    v.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(deg[0] * 65536.0 / 360.0), (s32)(deg[1] * 65536.0 / 360.0),
                 (s32)(deg[2] * 65536.0 / 360.0));
    MtxTransformFull(&v, &v);
    node->pos[0] = v.x + center[0];
    node->pos[1] = v.y + center[1];
    node->pos[2] = v.z + center[2];
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

void ChrObjScaleByMoveCmd(FieldObj2 *node, f32 *scl) {
    node->scl[0] *= scl[0];
    node->scl[1] *= scl[1];
    node->scl[2] *= scl[2];
}

void ChrObjScaleByXYZMoveCmd(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->scl[0] *= x;
    node->scl[1] *= y;
    node->scl[2] *= z;
}

void ChrObjSetMotionMoveCmd(FieldObj2 *node, s16 motion, f32 frame) {
    node->motion = motion;
    node->frame = frame;
}

void ChrObjSetMotionNumberMoveCmd(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 ChrObjGetMotionFrameMoveCmd(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void ChrObjSetMotionFrameMoveCmd(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}

/* holds the motion on its last frame */
void ChrObjMotionHoldEndMoveCmd(Animated *object) {
    Motion *motion = ChrModelGetMotion(object, object->motion);

    if (motion != NULL) {
        if (object->flags & 0x800) {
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

f32 ChrObjMotionLastFrameVecMoveCmd(Animated *object) {
    Motion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ChrObjSetFlagsMoveCmd(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->flags |= mask;
    } else {
        node->flags &= ~mask;
    }
}

void ChrObjSetFlags2MoveCmd(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->motion |= mask;
    } else {
        node->motion &= ~mask;
    }
}

/* Allocates the pool of move commands and empties the global list. */
void FldMoveCmdPoolInit(void) {
    FldMoveCmdPool *pool;
    s32 i;

    fldMoveCmdPool = pool = FieldStaticAlloc32(0x2C04);
    fldMoveCmdPool->count = 0x100;
    for (i = 0; i < fldMoveCmdPool->count; i++) {
        fldMoveCmdPool->slots[i].used = 0;
    }
    fldMoveCmdGlobalList = NULL;
}

/* Drops every move command, keeping the pool. */
void FldMoveCmdPoolClear(void) {
    s32 i;

    gFieldTalkActor = 0;
    for (i = 0; i < fldMoveCmdPool->count; i++) {
        fldMoveCmdPool->slots[i].used = 0;
    }
    fldMoveCmdGlobalList = 0;
}
