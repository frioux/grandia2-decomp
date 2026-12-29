/*
 * The copies of the vector helpers and model accessors that the source file
 * of the debug occasion pages begins with.
 */
#include "common.h"
#include "field_msg.h"
#include "field_vec.h"
#include "slots.h"
#include "field_obj.h"
#include "ninja.h"
#include "field_gph.h"

typedef struct {
    f32 x, y, z;
} Point;

typedef struct {
    u8 pad0[8];
    Point pos;
    u8 pad14[0x34];
    Point moved;
} Tracked;

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

extern u8 gMsgWideFont;  /* wide font */
extern u8 gMsgTextColor;  /* text color */
extern u8 gMsgBoxKind;  /* kind of the open box */
extern u8 *gMsgCursor; /* command or character being read */
extern u8 gMsgSoundWait;  /* waiting for a sound to load */
extern u16 gMsgCharDelay; /* frames per character */
extern u16 gMsgLineDelay; /* frames per line */
extern f32 gMsgScriptWait; /* script wait, in frames */
extern u16 gMsgAutoCloseTimer; /* frames until the message closes itself */
extern u16 D_00236EA8;
extern u8 gTextEdgeStyle;
extern u8 gFieldMenuOpen;
extern u16 gMsgNotedTimer; /* frames until the noted message is closed */
extern u16 gMsgNotedId; /* that message's id */

void MsgStateInit(void);
void MsgReset(void);
void MsgWindowInit(void);
void MsgPortraitsInit(void);
void MsgBoxesInit(void);
s32 FogIsOn(void);
void FadeGet(s32 *color, f32 *alpha);
void MsgClose(void);
void MsgFrameUpdate(void);
void MsgFrameDraw(void);
void MtxPushMatrix(s32 matrix);
void MtxTransformFull(f32 *in, f32 *out);
extern Motion *ChrModelGetMotion(Animated *, s16);

#define GTypeSize DebugObjTypeSize
#define VEC_SUFFIX G
#include "field_vec_funcs.h"

void ObjMoveToC(Tracked *t, Point *to) {
    f32 x, y, z;

    z = to->z;
    y = to->y;
    x = to->x;
    t->moved.x = x - t->pos.x;
    t->moved.y = y - t->pos.y;
    t->moved.z = z - t->pos.z;
    t->pos.x = x;
    t->pos.y = y;
    t->pos.z = z;
}

void ObjMoveToXYZC(FieldMover *m, f32 x, f32 y, f32 z) {
    f32 dx = x - m->pos.x;
    f32 oldY = m->pos.y;
    f32 oldZ = m->pos.z;

    m->moved.z = z - oldZ;
    m->pos.x = x;
    m->moved.x = dx;
    m->moved.y = y - oldY;
    m->pos.y = y;
    m->pos.z = z;
}

void ObjSetRotationC(NJS_OBJECT *o, f32 *degrees) {
    o->ang[0] = degrees[0] * 65536.0 / 360.0;
    o->ang[1] = degrees[1] * 65536.0 / 360.0;
    o->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjSetRotationXYZC(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->ang[0] = x * 65536.0 / 360.0;
    o->ang[1] = y * 65536.0 / 360.0;
    o->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleC(NJS_OBJECT *o, s32 *ang) {
    o->ang[0] = ang[0];
    o->ang[1] = ang[1];
    o->ang[2] = ang[2];
}

void ObjSetScaleC(NJS_OBJECT *o, NJS_VECTOR *scl) {
    o->scl.x = scl->x;
    o->scl.y = scl->y;
    o->scl.z = scl->z;
}

void ObjSetScaleXYZC(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->scl.x = x;
    o->scl.y = y;
    o->scl.z = z;
}

void ObjGetPositionC(NJS_OBJECT *o, NJS_VECTOR *pos) {
    pos->x = o->pos.x;
    pos->y = o->pos.y;
    pos->z = o->pos.z;
}

void ObjGetPositionXYZC(NJS_OBJECT *o, f32 *x, f32 *y, f32 *z) {
    *x = o->pos.x;
    *y = o->pos.y;
    *z = o->pos.z;
}

void ObjGetRotationC(NJS_OBJECT *o, f32 *degrees) {
    degrees[0] = o->ang[0] * 360.0 / 65536.0;
    degrees[1] = o->ang[1] * 360.0 / 65536.0;
    degrees[2] = o->ang[2] * 360.0 / 65536.0;
}

void ObjGetRotationXYZC(NJS_OBJECT *o, f32 *x, f32 *y, f32 *z) {
    *x = o->ang[0] * 360.0 / 65536.0;
    *y = o->ang[1] * 360.0 / 65536.0;
    *z = o->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleC(NJS_OBJECT *o, s32 *ang) {
    ang[0] = o->ang[0];
    ang[1] = o->ang[1];
    ang[2] = o->ang[2];
}

void ObjGetScaleC(NJS_OBJECT *o, NJS_VECTOR *scl) {
    scl->x = o->scl.x;
    scl->y = o->scl.y;
    scl->z = o->scl.z;
}

void ObjGetScaleXYZC(NJS_OBJECT *o, f32 *x, f32 *y, f32 *z) {
    *x = o->scl.x;
    *y = o->scl.y;
    *z = o->scl.z;
}

void ObjTranslateC(NJS_OBJECT *o, NJS_VECTOR *d) {
    o->pos.x += d->x;
    o->pos.y += d->y;
    o->pos.z += d->z;
}

void ObjTranslateXYZC(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->pos.x += x;
    o->pos.y += y;
    o->pos.z += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitC(FieldObj *obj, f32 *center, f32 *deg) {
    Vec4 v;

    v.x = obj->pos[0] - center[0];
    v.y = obj->pos[1] - center[1];
    v.z = obj->pos[2] - center[2];
    v.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(deg[0] * 65536.0 / 360.0), (s32)(deg[1] * 65536.0 / 360.0),
                 (s32)(deg[2] * 65536.0 / 360.0));
    MtxTransformFull(&v, &v);
    obj->pos[0] = v.x + center[0];
    obj->pos[1] = v.y + center[1];
    obj->pos[2] = v.z + center[2];
    obj->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    obj->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    obj->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

void ObjScaleByC(NJS_OBJECT *o, NJS_VECTOR *s) {
    o->scl.x *= s->x;
    o->scl.y *= s->y;
    o->scl.z *= s->z;
}

void ObjScaleByXYZC(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->scl.x *= x;
    o->scl.y *= y;
    o->scl.z *= z;
}

void ObjSetAlphaD(FieldObj2 *o, s8 value) {
    o->alpha = value;
}

void ObjGetAlphaD(FieldObj2 *o, s32 *alpha) {
    *alpha = o->alpha;
}

void ObjSetPositionD(FieldObj2 *o, NJS_VECTOR *pos) {
    o->pos[0] = pos->x;
    o->pos[1] = pos->y;
    o->pos[2] = pos->z;
}

void ObjSetPositionXYZD(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->pos[0] = x;
    o->pos[1] = y;
    o->pos[2] = z;
}

void ObjSetRotationD(FieldObj2 *o, f32 *degrees) {
    o->ang[0] = degrees[0] * 65536.0 / 360.0;
    o->ang[1] = degrees[1] * 65536.0 / 360.0;
    o->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjSetRotationXYZD(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->ang[0] = x * 65536.0 / 360.0;
    o->ang[1] = y * 65536.0 / 360.0;
    o->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleD(FieldObj2 *o, s32 *ang) {
    o->ang[0] = ang[0];
    o->ang[1] = ang[1];
    o->ang[2] = ang[2];
}

void ObjSetScaleD(FieldObj2 *o, NJS_VECTOR *scl) {
    o->scl[0] = scl->x;
    o->scl[1] = scl->y;
    o->scl[2] = scl->z;
}

void ObjSetScaleXYZD(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->scl[0] = x;
    o->scl[1] = y;
    o->scl[2] = z;
}

void ObjGetPositionD(FieldObj2 *o, NJS_VECTOR *pos) {
    pos->x = o->pos[0];
    pos->y = o->pos[1];
    pos->z = o->pos[2];
}

void ObjGetPositionXYZD(FieldObj2 *o, f32 *x, f32 *y, f32 *z) {
    *x = o->pos[0];
    *y = o->pos[1];
    *z = o->pos[2];
}

void ObjGetRotationD(FieldObj2 *o, f32 *degrees) {
    degrees[0] = o->ang[0] * 360.0 / 65536.0;
    degrees[1] = o->ang[1] * 360.0 / 65536.0;
    degrees[2] = o->ang[2] * 360.0 / 65536.0;
}

void ObjGetRotationXYZD(FieldObj2 *o, f32 *x, f32 *y, f32 *z) {
    *x = o->ang[0] * 360.0 / 65536.0;
    *y = o->ang[1] * 360.0 / 65536.0;
    *z = o->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleD(FieldObj2 *o, s32 *ang) {
    ang[0] = o->ang[0];
    ang[1] = o->ang[1];
    ang[2] = o->ang[2];
}

void ObjGetScaleD(FieldObj2 *o, NJS_VECTOR *scl) {
    scl->x = o->scl[0];
    scl->y = o->scl[1];
    scl->z = o->scl[2];
}

void ObjGetScaleXYZD(FieldObj2 *o, f32 *x, f32 *y, f32 *z) {
    *x = o->scl[0];
    *y = o->scl[1];
    *z = o->scl[2];
}

void ObjTranslateD(FieldObj2 *o, NJS_VECTOR *d) {
    o->pos[0] += d->x;
    o->pos[1] += d->y;
    o->pos[2] += d->z;
}

void ObjTranslateXYZD(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->pos[0] += x;
    o->pos[1] += y;
    o->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitD(FieldObj2 *obj, f32 *center, f32 *deg) {
    Vec4 v;

    v.x = obj->pos[0] - center[0];
    v.y = obj->pos[1] - center[1];
    v.z = obj->pos[2] - center[2];
    v.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(deg[0] * 65536.0 / 360.0), (s32)(deg[1] * 65536.0 / 360.0),
                 (s32)(deg[2] * 65536.0 / 360.0));
    MtxTransformFull(&v, &v);
    obj->pos[0] = v.x + center[0];
    obj->pos[1] = v.y + center[1];
    obj->pos[2] = v.z + center[2];
    obj->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    obj->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    obj->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

void ObjScaleByD(FieldObj2 *o, NJS_VECTOR *s) {
    o->scl[0] *= s->x;
    o->scl[1] *= s->y;
    o->scl[2] *= s->z;
}

void ObjScaleByXYZD(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->scl[0] *= x;
    o->scl[1] *= y;
    o->scl[2] *= z;
}

void ObjSetMotionC(FieldModel *model, s16 motion, f32 frame) {
    model->motion = motion;
    model->frame = frame;
}

void ObjSetMotionNumberC(FieldModel *model, s16 motion) {
    model->motion = motion;
}

f32 ObjGetMotionFrameC(FieldModel *model) {
    return model->frame;
}

void ObjSetMotionFrameC(FieldModel *model, f32 frame) {
    model->frame = frame;
}

/* holds the motion on its last frame */
void ObjMotionHoldEndC(Animated *object) {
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

/* holds the motion on its last frame */
f32 ObjMotionLastFrameC(Animated *object) {
    Motion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}
