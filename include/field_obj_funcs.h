/*
 * The accessors of a model's place and motion that several of the field's
 * source files begin with, each its own copy: see field_vec_funcs.h.
 *
 *     #define OBJ_SUFFIX Guest
 *     #include "field_obj_funcs.h"
 *
 * Obj... place a model. ChrObj... place a node of one; but the last ones, from
 * the alpha and the motion on, are for the model again. Rotations are in degrees,
 * angles in units of 0x10000 to the turn.
 */
#ifndef OBJ_SUFFIX
#error "define OBJ_SUFFIX, the name of this file's copies"
#endif

#include "field_parts.h"

#define OBJ_PASTE_2(a, b) a##b
#define OBJ_PASTE(a, b) OBJ_PASTE_2(a, b)
#define OBJ_NAME(name) OBJ_PASTE(name, OBJ_SUFFIX)

#define ObjMoveTo OBJ_NAME(ObjMoveTo)
#define ObjMoveToXYZ OBJ_NAME(ObjMoveToXYZ)
#define ObjSetRotation OBJ_NAME(ObjSetRotation)
#define ObjSetRotationXYZ OBJ_NAME(ObjSetRotationXYZ)
#define ObjSetAngle OBJ_NAME(ObjSetAngle)
#define ObjSetScale OBJ_NAME(ObjSetScale)
#define ObjSetScaleXYZ OBJ_NAME(ObjSetScaleXYZ)
#define ObjGetPosition OBJ_NAME(ObjGetPosition)
#define ObjGetPositionXYZ OBJ_NAME(ObjGetPositionXYZ)
#define ObjGetRotation OBJ_NAME(ObjGetRotation)
#define ObjGetRotationXYZ OBJ_NAME(ObjGetRotationXYZ)
#define ObjGetAngle OBJ_NAME(ObjGetAngle)
#define ObjGetScale OBJ_NAME(ObjGetScale)
#define ObjGetScaleXYZ OBJ_NAME(ObjGetScaleXYZ)
#define ObjTranslate OBJ_NAME(ObjTranslate)
#define ObjTranslateXYZ OBJ_NAME(ObjTranslateXYZ)
#define ObjOrbit OBJ_NAME(ObjOrbit)
#define ObjScaleBy OBJ_NAME(ObjScaleBy)
#define ObjScaleByXYZ OBJ_NAME(ObjScaleByXYZ)
#define ChrObjSetAlpha OBJ_NAME(ChrObjSetAlpha)
#define ChrObjGetAlpha OBJ_NAME(ChrObjGetAlpha)
#define ChrObjSetPosition OBJ_NAME(ChrObjSetPosition)
#define ChrObjSetPositionXYZ OBJ_NAME(ChrObjSetPositionXYZ)
#define ChrObjSetRotation OBJ_NAME(ChrObjSetRotation)
#define ChrObjSetRotationXYZ OBJ_NAME(ChrObjSetRotationXYZ)
#define ChrObjSetAngle OBJ_NAME(ChrObjSetAngle)
#define ChrObjSetScale OBJ_NAME(ChrObjSetScale)
#define ChrObjSetScaleXYZ OBJ_NAME(ChrObjSetScaleXYZ)
#define ChrObjGetPosition OBJ_NAME(ChrObjGetPosition)
#define ChrObjGetPositionXYZ OBJ_NAME(ChrObjGetPositionXYZ)
#define ChrObjGetRotation OBJ_NAME(ChrObjGetRotation)
#define ChrObjGetRotationXYZ OBJ_NAME(ChrObjGetRotationXYZ)
#define ChrObjGetAngle OBJ_NAME(ChrObjGetAngle)
#define ChrObjGetScale OBJ_NAME(ChrObjGetScale)
#define ChrObjGetScaleXYZ OBJ_NAME(ChrObjGetScaleXYZ)
#define ChrObjTranslate OBJ_NAME(ChrObjTranslate)
#define ChrObjTranslateXYZ OBJ_NAME(ChrObjTranslateXYZ)
#define ChrObjOrbit OBJ_NAME(ChrObjOrbit)
#define ChrObjScaleBy OBJ_NAME(ChrObjScaleBy)
#define ChrObjScaleByXYZ OBJ_NAME(ChrObjScaleByXYZ)
#define ChrObjSetMotion OBJ_NAME(ChrObjSetMotion)
#define ChrObjSetMotionNumber OBJ_NAME(ChrObjSetMotionNumber)
#define ChrObjGetMotionFrame OBJ_NAME(ChrObjGetMotionFrame)
#define ChrObjSetMotionFrame OBJ_NAME(ChrObjSetMotionFrame)
#define ChrObjMotionHoldEnd OBJ_NAME(ChrObjMotionHoldEnd)
#define ChrObjMotionLastFrame OBJ_NAME(ChrObjMotionLastFrame)
#define ChrObjSetFlags OBJ_NAME(ChrObjSetFlags)
#define ChrObjSetFlags2 OBJ_NAME(ChrObjSetFlags2)

/* moves a model and remembers how far that was */
void ObjMoveTo(ChrModel *model, f32 *pos) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];

    model->delta[0] = x - model->pos[0];
    model->delta[1] = y - model->pos[1];
    model->delta[2] = z - model->pos[2];
    model->pos[0] = x;
    model->pos[1] = y;
    model->pos[2] = z;
}

void ObjMoveToXYZ(ChrModel *model, f32 x, f32 y, f32 z) {
    model->delta[0] = x - model->pos[0];
    model->delta[1] = y - model->pos[1];
    model->delta[2] = z - model->pos[2];
    model->pos[0] = x;
    model->pos[1] = y;
    model->pos[2] = z;
}

void ObjSetRotation(ChrModel *model, f32 *degrees) {
    model->ang[0] = degrees[0] * 65536.0 / 360.0;
    model->ang[1] = degrees[1] * 65536.0 / 360.0;
    model->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjSetRotationXYZ(ChrModel *model, f32 x, f32 y, f32 z) {
    model->ang[0] = x * 65536.0 / 360.0;
    model->ang[1] = y * 65536.0 / 360.0;
    model->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngle(ChrModel *model, s32 *angle) {
    model->ang[0] = angle[0];
    model->ang[1] = angle[1];
    model->ang[2] = angle[2];
}

void ObjSetScale(ChrModel *model, f32 *scale) {
    model->scl[0] = scale[0];
    model->scl[1] = scale[1];
    model->scl[2] = scale[2];
}

void ObjSetScaleXYZ(ChrModel *model, f32 x, f32 y, f32 z) {
    model->scl[0] = x;
    model->scl[1] = y;
    model->scl[2] = z;
}

void ObjGetPosition(ChrModel *model, f32 *pos) {
    pos[0] = model->pos[0];
    pos[1] = model->pos[1];
    pos[2] = model->pos[2];
}

void ObjGetPositionXYZ(ChrModel *model, f32 *x, f32 *y, f32 *z) {
    *x = model->pos[0];
    *y = model->pos[1];
    *z = model->pos[2];
}

void ObjGetRotation(ChrModel *model, f32 *degrees) {
    degrees[0] = model->ang[0] * 360.0 / 65536.0;
    degrees[1] = model->ang[1] * 360.0 / 65536.0;
    degrees[2] = model->ang[2] * 360.0 / 65536.0;
}

void ObjGetRotationXYZ(ChrModel *model, f32 *x, f32 *y, f32 *z) {
    *x = model->ang[0] * 360.0 / 65536.0;
    *y = model->ang[1] * 360.0 / 65536.0;
    *z = model->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngle(ChrModel *model, s32 *angle) {
    angle[0] = model->ang[0];
    angle[1] = model->ang[1];
    angle[2] = model->ang[2];
}

void ObjGetScale(ChrModel *model, f32 *scale) {
    scale[0] = model->scl[0];
    scale[1] = model->scl[1];
    scale[2] = model->scl[2];
}

void ObjGetScaleXYZ(ChrModel *model, f32 *x, f32 *y, f32 *z) {
    *x = model->scl[0];
    *y = model->scl[1];
    *z = model->scl[2];
}

void ObjTranslate(ChrModel *model, f32 *by) {
    model->pos[0] += by[0];
    model->pos[1] += by[1];
    model->pos[2] += by[2];
}

void ObjTranslateXYZ(ChrModel *model, f32 x, f32 y, f32 z) {
    model->pos[0] += x;
    model->pos[1] += y;
    model->pos[2] += z;
}

/* Turns the model's position about `center` and gives it the same angles. */
void ObjOrbit(ChrModel *model, f32 *center, f32 *degrees) {
    FieldVec4 offset;

    offset.x = model->pos[0] - center[0];
    offset.y = model->pos[1] - center[1];
    offset.z = model->pos[2] - center[2];
    offset.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(degrees[0] * 65536.0 / 360.0), (s32)(degrees[1] * 65536.0 / 360.0),
                (s32)(degrees[2] * 65536.0 / 360.0));
    MtxTransformFull(&offset, &offset);
    model->pos[0] = offset.x + center[0];
    model->pos[1] = offset.y + center[1];
    model->pos[2] = offset.z + center[2];
    model->ang[0] = degrees[0] * 65536.0 / 360.0;
    model->ang[1] = degrees[1] * 65536.0 / 360.0;
    model->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjScaleBy(ChrModel *model, f32 *by) {
    model->scl[0] *= by[0];
    model->scl[1] *= by[1];
    model->scl[2] *= by[2];
}

void ObjScaleByXYZ(ChrModel *model, f32 x, f32 y, f32 z) {
    model->scl[0] *= x;
    model->scl[1] *= y;
    model->scl[2] *= z;
}

void ChrObjSetAlpha(ChrModel *model, s8 alpha) {
    model->alpha = alpha;
}

void ChrObjGetAlpha(ChrModel *model, s32 *alpha) {
    *alpha = model->alpha;
}

void ChrObjSetPosition(FieldNode *node, f32 *pos) {
    node->pos[0] = pos[0];
    node->pos[1] = pos[1];
    node->pos[2] = pos[2];
}

void ChrObjSetPositionXYZ(FieldNode *node, f32 x, f32 y, f32 z) {
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}

void ChrObjSetRotation(FieldNode *node, f32 *degrees) {
    node->angle[0] = degrees[0] * 65536.0 / 360.0;
    node->angle[1] = degrees[1] * 65536.0 / 360.0;
    node->angle[2] = degrees[2] * 65536.0 / 360.0;
}

void ChrObjSetRotationXYZ(FieldNode *node, f32 x, f32 y, f32 z) {
    node->angle[0] = x * 65536.0 / 360.0;
    node->angle[1] = y * 65536.0 / 360.0;
    node->angle[2] = z * 65536.0 / 360.0;
}

void ChrObjSetAngle(FieldNode *node, s32 *angle) {
    node->angle[0] = angle[0];
    node->angle[1] = angle[1];
    node->angle[2] = angle[2];
}

void ChrObjSetScale(FieldNode *node, f32 *scale) {
    node->scale[0] = scale[0];
    node->scale[1] = scale[1];
    node->scale[2] = scale[2];
}

void ChrObjSetScaleXYZ(FieldNode *node, f32 x, f32 y, f32 z) {
    node->scale[0] = x;
    node->scale[1] = y;
    node->scale[2] = z;
}

void ChrObjGetPosition(FieldNode *node, f32 *pos) {
    pos[0] = node->pos[0];
    pos[1] = node->pos[1];
    pos[2] = node->pos[2];
}

void ChrObjGetPositionXYZ(FieldNode *node, f32 *x, f32 *y, f32 *z) {
    *x = node->pos[0];
    *y = node->pos[1];
    *z = node->pos[2];
}

void ChrObjGetRotation(FieldNode *node, f32 *degrees) {
    degrees[0] = node->angle[0] * 360.0 / 65536.0;
    degrees[1] = node->angle[1] * 360.0 / 65536.0;
    degrees[2] = node->angle[2] * 360.0 / 65536.0;
}

void ChrObjGetRotationXYZ(FieldNode *node, f32 *x, f32 *y, f32 *z) {
    *x = node->angle[0] * 360.0 / 65536.0;
    *y = node->angle[1] * 360.0 / 65536.0;
    *z = node->angle[2] * 360.0 / 65536.0;
}

void ChrObjGetAngle(FieldNode *node, s32 *angle) {
    angle[0] = node->angle[0];
    angle[1] = node->angle[1];
    angle[2] = node->angle[2];
}

void ChrObjGetScale(FieldNode *node, f32 *scale) {
    scale[0] = node->scale[0];
    scale[1] = node->scale[1];
    scale[2] = node->scale[2];
}

void ChrObjGetScaleXYZ(FieldNode *node, f32 *x, f32 *y, f32 *z) {
    *x = node->scale[0];
    *y = node->scale[1];
    *z = node->scale[2];
}

void ChrObjTranslate(FieldNode *node, f32 *by) {
    node->pos[0] += by[0];
    node->pos[1] += by[1];
    node->pos[2] += by[2];
}

void ChrObjTranslateXYZ(FieldNode *node, f32 x, f32 y, f32 z) {
    node->pos[0] += x;
    node->pos[1] += y;
    node->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ChrObjOrbit(FieldNode *node, f32 *center, f32 *degrees) {
    FieldVec4 offset;

    offset.x = node->pos[0] - center[0];
    offset.y = node->pos[1] - center[1];
    offset.z = node->pos[2] - center[2];
    offset.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(degrees[0] * 65536.0 / 360.0), (s32)(degrees[1] * 65536.0 / 360.0),
                (s32)(degrees[2] * 65536.0 / 360.0));
    MtxTransformFull(&offset, &offset);
    node->pos[0] = offset.x + center[0];
    node->pos[1] = offset.y + center[1];
    node->pos[2] = offset.z + center[2];
    node->angle[0] = degrees[0] * 65536.0 / 360.0;
    node->angle[1] = degrees[1] * 65536.0 / 360.0;
    node->angle[2] = degrees[2] * 65536.0 / 360.0;
}

void ChrObjScaleBy(FieldNode *node, f32 *by) {
    node->scale[0] *= by[0];
    node->scale[1] *= by[1];
    node->scale[2] *= by[2];
}

void ChrObjScaleByXYZ(FieldNode *node, f32 x, f32 y, f32 z) {
    node->scale[0] *= x;
    node->scale[1] *= y;
    node->scale[2] *= z;
}

void ChrObjSetMotion(ChrModel *model, s16 motion, f32 frame) {
    model->motion = motion;
    model->frame = frame;
}

void ChrObjSetMotionNumber(ChrModel *model, s16 motion) {
    model->motion = motion;
}

f32 ChrObjGetMotionFrame(ChrModel *model) {
    return model->frame;
}

void ChrObjSetMotionFrame(ChrModel *model, f32 frame) {
    model->frame = frame;
}

/* holds the motion on its last frame */
void ChrObjMotionHoldEnd(ChrModel *model) {
    ChrMotion *motion = ChrModelGetMotion(model, model->motion);

    if (motion != NULL) {
        if (model->attr & CHR_MODEL_LOOP) {
            if (model->frame + 2.0f >= motion->frames) {
                model->frame = motion->frames - 2.0f;
            }
        } else {
            if (model->frame + 1.0f >= motion->frames) {
                model->frame = motion->frames - 1.0f;
            }
        }
    }
}

f32 ChrObjMotionLastFrame(ChrModel *model) {
    ChrMotion *motion = ChrModelGetMotion(model, model->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ChrObjSetFlags(ChrModel *model, s32 flags, s32 on) {
    if (on != 0) {
        model->attr |= flags;
    } else {
        model->attr &= ~flags;
    }
}

/* the node's draw mode */
void ChrObjSetFlags2(FieldNode *node, s32 flags, s32 on) {
    if (on != 0) {
        node->command |= flags;
    } else {
        node->command &= ~flags;
    }
}
