/* Occasions (Occ): the map's scripted things. Their list, calls, waking and the helpers they move objects with. */
#include "common.h"
#include "field_obj.h"
#include "field_msg.h"
#include "field_vec.h"
#include "slots.h"
#include "field_gph.h"
#include "field_party.h"
#include "field_evtarea.h"
#include "field_occ.h"
#include "field_mappath.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    s32 pad0;
    u32 frames;
} Motion;

/* bank 1: the occasions stand still while it is set */
#define FLAG_OCC_PAUSED 0xC4

void MtxPushMatrix(s32 matrix);
void MtxTransformFull(Vec4 *out, Vec4 *in);
extern Motion *ChrModelGetMotion(Animated *, s16);
extern MapPathWork *mapPathWork;
extern f32 *mapSplineSecondDeriv[3];
extern f32 *mapSplineTriUpper;
extern f32 *mapSplineTriDiag;
extern f32 *mapSplineStepLengths;
extern void *FldMemAlloc(s32 size);
s32 EvtAreaGetResult(s32);
s32 EvtFlagGetByType(s32, s32);
s32 OccCondCheck(OccCond *);
extern s16 gOccKindPassTable[];
void FieldMapRequest(s32, s32);
FieldModelPart *ChrModelFindPart(FieldActorModel *, s32);
FieldActorModel *FldObjGet(s32);

void OccCallBackward(OccEntry *o);
void OccCallBackwardStart(OccEntry *o);
void OccCallBegin(OccEntry *o);
void OccCallForward(OccEntry *o);
void OccCallForwardStart(OccEntry *o);
void OccEnd(OccEntry *o);

s32 OccTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirOcc(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirOcc(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirOcc(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirOcc(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterDirOcc(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirOcc(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecAddPointOcc(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

/* 1 / sqrt */
void VecSubPointOcc(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWOcc(f32 *v) {
    f32 x = (s32)v[0];

    v[0] = -v[3];
    v[3] = x;
}

void VecScaleOcc(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecMidOcc(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

/* 1 / sqrt */
void VecAddOcc(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

/* 1 / sqrt */
void VecSubOcc(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

/* 1 / sqrt */
void VecMulOcc(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Occ(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecCopyOcc(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterOcc(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeOcc(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecCrossOcc(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotOcc(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisOcc(f32 *in, f32 *out) {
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

/* Sets the position and keeps the step it took. */
void ObjMoveToOcc(FieldObjMoved *node, f32 *pos) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];

    node->delta[0] = x - node->pos[0];
    node->delta[1] = y - node->pos[1];
    node->delta[2] = z - node->pos[2];
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}

void ObjMoveToXYZOcc(FieldObjMoved *node, f32 x, f32 y, f32 z) {
    node->delta[0] = x - node->pos[0];
    node->delta[1] = y - node->pos[1];
    node->delta[2] = z - node->pos[2];
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationOcc(FieldObj *node, f32 *deg) {
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

/* The same from three values. */
void ObjSetRotationXYZOcc(FieldObj *node, f32 x, f32 y, f32 z) {
    node->ang[0] = (s32)(x * 65536.0 / 360.0);
    node->ang[1] = (s32)(y * 65536.0 / 360.0);
    node->ang[2] = (s32)(z * 65536.0 / 360.0);
}

void ObjSetAngleOcc(FieldObj *node, s32 *ang) {
    node->ang[0] = ang[0];
    node->ang[1] = ang[1];
    node->ang[2] = ang[2];
}

void ObjSetScaleOcc(FieldObj *node, f32 *scl) {
    node->scl[0] = scl[0];
    node->scl[1] = scl[1];
    node->scl[2] = scl[2];
}

void ObjSetScaleXYZOcc(FieldObj *node, f32 x, f32 y, f32 z) {
    node->scl[0] = x;
    node->scl[1] = y;
    node->scl[2] = z;
}

void ObjGetPositionOcc(FieldObj *node, f32 *pos) {
    pos[0] = node->pos[0];
    pos[1] = node->pos[1];
    pos[2] = node->pos[2];
}

void ObjGetPositionXYZOcc(FieldObj *node, f32 *x, f32 *y, f32 *z) {
    *x = node->pos[0];
    *y = node->pos[1];
    *z = node->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationOcc(FieldObj *node, f32 *deg) {
    deg[0] = node->ang[0] * 360.0 / 65536.0;
    deg[1] = node->ang[1] * 360.0 / 65536.0;
    deg[2] = node->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZOcc(FieldObj *node, f32 *x, f32 *y, f32 *z) {
    *x = node->ang[0] * 360.0 / 65536.0;
    *y = node->ang[1] * 360.0 / 65536.0;
    *z = node->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleOcc(FieldObj *node, s32 *ang) {
    ang[0] = node->ang[0];
    ang[1] = node->ang[1];
    ang[2] = node->ang[2];
}

void ObjGetScaleOcc(FieldObj *node, f32 *scl) {
    scl[0] = node->scl[0];
    scl[1] = node->scl[1];
    scl[2] = node->scl[2];
}

void ObjGetScaleXYZOcc(FieldObj *node, f32 *x, f32 *y, f32 *z) {
    *x = node->scl[0];
    *y = node->scl[1];
    *z = node->scl[2];
}

void ObjTranslateOcc(FieldObj *node, f32 *move) {
    node->pos[0] += move[0];
    node->pos[1] += move[1];
    node->pos[2] += move[2];
}

void ObjTranslateXYZOcc(FieldObj *node, f32 x, f32 y, f32 z) {
    node->pos[0] += x;
    node->pos[1] += y;
    node->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitOcc(FieldObj *node, f32 *center, f32 *deg) {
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

void ObjScaleByOcc(FieldObj *node, f32 *scl) {
    node->scl[0] *= scl[0];
    node->scl[1] *= scl[1];
    node->scl[2] *= scl[2];
}

void ObjScaleByXYZOcc(FieldObj *node, f32 x, f32 y, f32 z) {
    node->scl[0] *= x;
    node->scl[1] *= y;
    node->scl[2] *= z;
}

void ChrObjSetAlphaOcc(FieldObj2 *node, s8 value) {
    node->alpha = value;
}

void ChrObjGetAlphaOcc(FieldObj2 *node, s32 *value) {
    *value = node->alpha;
}

void ChrObjSetPositionOcc(FieldObj2 *node, f32 *pos) {
    node->pos[0] = pos[0];
    node->pos[1] = pos[1];
    node->pos[2] = pos[2];
}

void ChrObjSetPositionXYZOcc(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ChrObjSetRotationOcc(FieldObj2 *node, f32 *deg) {
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

/* The same from three values. */
void ChrObjSetRotationXYZOcc(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->ang[0] = (s32)(x * 65536.0 / 360.0);
    node->ang[1] = (s32)(y * 65536.0 / 360.0);
    node->ang[2] = (s32)(z * 65536.0 / 360.0);
}

void ChrObjSetAngleOcc(FieldObj2 *node, s32 *ang) {
    node->ang[0] = ang[0];
    node->ang[1] = ang[1];
    node->ang[2] = ang[2];
}

void ChrObjSetScaleOcc(FieldObj2 *node, f32 *scl) {
    node->scl[0] = scl[0];
    node->scl[1] = scl[1];
    node->scl[2] = scl[2];
}

void ChrObjSetScaleXYZOcc(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->scl[0] = x;
    node->scl[1] = y;
    node->scl[2] = z;
}

void ChrObjGetPositionOcc(FieldObj2 *node, f32 *pos) {
    pos[0] = node->pos[0];
    pos[1] = node->pos[1];
    pos[2] = node->pos[2];
}

void ChrObjGetPositionXYZOcc(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->pos[0];
    *y = node->pos[1];
    *z = node->pos[2];
}

/* The node's angles in degrees. */
void ChrObjGetRotationOcc(FieldObj2 *node, f32 *deg) {
    deg[0] = node->ang[0] * 360.0 / 65536.0;
    deg[1] = node->ang[1] * 360.0 / 65536.0;
    deg[2] = node->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ChrObjGetRotationXYZOcc(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->ang[0] * 360.0 / 65536.0;
    *y = node->ang[1] * 360.0 / 65536.0;
    *z = node->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetAngleOcc(FieldObj2 *node, s32 *ang) {
    ang[0] = node->ang[0];
    ang[1] = node->ang[1];
    ang[2] = node->ang[2];
}

void ChrObjGetScaleOcc(FieldObj2 *node, f32 *scl) {
    scl[0] = node->scl[0];
    scl[1] = node->scl[1];
    scl[2] = node->scl[2];
}

void ChrObjGetScaleXYZOcc(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->scl[0];
    *y = node->scl[1];
    *z = node->scl[2];
}

void ChrObjTranslateOcc(FieldObj2 *node, f32 *move) {
    node->pos[0] += move[0];
    node->pos[1] += move[1];
    node->pos[2] += move[2];
}

void ChrObjTranslateXYZOcc(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->pos[0] += x;
    node->pos[1] += y;
    node->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ChrObjOrbitOcc(FieldObj2 *node, f32 *center, f32 *deg) {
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

void ChrObjScaleByOcc(FieldObj2 *node, f32 *scl) {
    node->scl[0] *= scl[0];
    node->scl[1] *= scl[1];
    node->scl[2] *= scl[2];
}

void ChrObjScaleByXYZOcc(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->scl[0] *= x;
    node->scl[1] *= y;
    node->scl[2] *= z;
}

void ChrObjSetMotionOcc(FieldObj2 *node, s16 motion, f32 frame) {
    node->motion = motion;
    node->frame = frame;
}

void ChrObjSetMotionNumberOcc(FieldObj2 *node, s16 value) {
    node->motion = value;
}

f32 ChrObjGetMotionFrameOcc(FieldObj2 *node) {
    return node->frame;
}

void ChrObjSetMotionFrameOcc(FieldObj2 *node, f32 value) {
    node->frame = value;
}

/* holds the motion on its last frame */
void ChrObjMotionHoldEndOcc(Animated *object) {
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

f32 ChrObjMotionLastFrameOcc(Animated *item) {
    Motion *f = ChrModelGetMotion(item, item->motion);

    if (f == 0) {
        return -1.0f;
    }
    return f->frames - 2;
}

void ChrObjSetFlagsOcc(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->flags |= mask;
    } else {
        node->flags &= ~mask;
    }
}

void ChrObjSetFlags2Occ(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->motion |= mask;
    } else {
        node->motion &= ~mask;
    }
}

/* Moves the area there and keeps the step it took. */
void EvtAreaSetPosOcc(EvtArea *area, f32 *pos) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];

    f32 dx = x - area->pos[0];
    f32 dy = y - area->pos[1];
    f32 dz = z - area->pos[2];

    area->pos[0] = x;
    area->pos[1] = y;
    area->pos[2] = z;
    area->move[0] = dx;
    area->move[1] = dy;
    area->move[2] = dz;
}

void EvtAreaGetPosOcc(EvtArea *area, f32 *pos) {
    pos[0] = area->pos[0];
    pos[1] = area->pos[1];
    pos[2] = area->pos[2];
}

void EvtAreaMoveOcc(EvtArea *area, f32 *move) {
    f32 x = move[0];
    f32 y = move[1];
    f32 z = move[2];

    area->move[0] = x;
    area->move[1] = y;
    area->pos[0] += x;
    area->pos[1] += y;
    area->move[2] = z;
    area->pos[2] += z;
}

void EvtAreaClearMove(EvtArea *area) {
    area->move[0] = 0.0f;
    area->move[1] = 0.0f;
    area->move[2] = 0.0f;
}

/* Lays the path work and the splines' five arrays out from base and gives back
 * the end of the block. */
u8 *MapPathInit(u8 *base) {
    f32 *p = (f32 *)(base + sizeof(MapPathWork));

    mapSplineSecondDeriv[0] = p;
    p += 21;
    mapSplineSecondDeriv[1] = p;
    p += 21;
    mapSplineSecondDeriv[2] = p;
    p += 21;
    mapSplineTriUpper = p;
    p += 21;
    mapSplineTriDiag = p;
    p += 21;
    mapPathWork = (MapPathWork *)base;
    mapSplineStepLengths = p;
    occTable->count = 0;
    return base + 0x1AAD4;
}

/* the list of occasions, from the field's heap */
void OccAlloc(s32 count) {
    OccEntry *items;

    occTable->count = count;
    if (count != 0) {
        items = FldMemAlloc(count * sizeof(OccEntry));
        if (items != NULL) {
            occTable->items = items;
            return;
        }
        occTable->count = 0;
        occTable->items = NULL;
    }
}

void MapPathClearSlots(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        mapPathWork->smallUsed[i] = 0;
        mapPathWork->bigUsed[i] = 0;
    }
}

void OccClearCount(void) {
    occTable->count = 0;
}

void OccSetCount(s32 count) {
    occTable->count = count;
}

OccEntry *OccGet(s32 index) {
    return &occTable->items[index];
}

OccEntry *OccFindById(s32 id) {
    s32 n;
    s32 i;
    OccEntry *e;

    n = occTable->count;
    for (i = 0; i < n; i++) {
        e = &occTable->items[i];
        if (e->id == id) return e;
    }
    return NULL;
}

s32 OccGetCount(void) {
    return occTable->count;
}

/* steps the running occasions through their states and wakes those whose condition or area says so; the kinds are done in two passes */
void OccUpdate(void) {
    s32 pass;
    s32 i;
    OccEntry *e;
    s32 r;
    s32 r2;

    if (EvtFlagGetByType(1, FLAG_OCC_PAUSED)) {
        return;
    }
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < occTable->count; i++) {
            e = &occTable->items[i];
            if (gOccKindPassTable[e->kind] != pass) {
                continue;
            }
            if (e->flags & OCC_FLAG_RUNNING) {
                switch (e->state) {
                case OCC_STATE_ASLEEP:
                    break;
                case OCC_STATE_WOKEN:
                    if (OccCondCheck(&e->cond) == 0) {
                        e->state = OCC_STATE_ASLEEP;
                        e->flags &= ~(OCC_FLAG_RUNNING | OCC_FLAG_STOPPING);
                        break;
                    }
                    e->state = OCC_STATE_STARTING;
                    e->flags &= ~OCC_FLAG_STOPPING;
                    e->timer = e->startDelay;
                case OCC_STATE_STARTING:
                    if (e->timer > 0) {
                        e->timer--;
                        break;
                    }
                    e->state = OCC_STATE_DELAY;
                    e->timer = e->delay;
                    OccCallBegin(e);
                    if (!(e->flags & OCC_FLAG_RUNNING)) {
                        break;
                    }
                case OCC_STATE_DELAY:
                delay:
                    if (e->timer > 0) {
                        e->timer--;
                        break;
                    }
                    e->state = OCC_STATE_FORWARD;
                    OccCallForwardStart(e);
                    if (e->flags & OCC_FLAG_RUNNING) {
                        if (e->timer > 0) {
                            e->timer--;
                            OccCallForward(e);
                        } else {
                            OccEnd(e);
                        }
                    }
                    break;
                case OCC_STATE_FORWARD:
                    if (e->timer > 0) {
                        e->timer--;
                        OccCallForward(e);
                        break;
                    }
                    if (e->flags & OCC_FLAG_TWO_WAY) {
                        r2 = EvtAreaGetResult(e->areaId);
                        if (((r2 & 0xF) >> 1) == 3 && (r2 & 1)) {
                            break;
                        }
                        e->state = OCC_STATE_BACK_DELAY;
                        e->timer = e->backDelay;
                        goto backDelay;
                    }
                    if ((e->flags & OCC_FLAG_LOOPS) && !(e->flags & OCC_FLAG_STOPPING)) {
                        e->state = OCC_STATE_DELAY;
                        e->timer = e->delay;
                        goto delay;
                    }
                    OccEnd(e);
                    break;
                case OCC_STATE_BACK_DELAY:
                backDelay:
                    if (e->timer > 0) {
                        e->timer--;
                        break;
                    }
                    e->state = OCC_STATE_BACKWARD;
                    OccCallBackwardStart(e);
                case OCC_STATE_BACKWARD:
                    if (e->timer > 0) {
                        e->timer--;
                        OccCallBackward(e);
                        break;
                    }
                    if ((e->flags & OCC_FLAG_LOOPS) && !(e->flags & OCC_FLAG_STOPPING)) {
                        e->state = OCC_STATE_DELAY;
                        e->timer = e->delay;
                        goto delay;
                    }
                    OccEnd(e);
                    break;
                default:
                    e->state = OCC_STATE_ASLEEP;
                    e->flags &= ~(OCC_FLAG_RUNNING | OCC_FLAG_STOPPING);
                    break;
                }
            } else {
                /* matching quirk: the two bits are tested through a view of the
                   entry that starts on a word boundary */
                if (((OccStartView *)e)->condition && !((OccStartView *)e)->seen
                    && OccCondCheck(&e->cond) == 1) {
                    e->flags |= OCC_FLAG_SEEN;
                    OccWake(i);
                }
                r = EvtAreaGetResult(e->areaId);
                if (e->kind == OCC_KIND_TRAP) {
                    if (r & 0xF0) {
                        e->params.trap.mask = r >> 4; /* who is in it */
                        OccWake(i);
                    }
                } else {
                    switch ((r & 0xE) >> 1) {
                    case 0:
                    case 1:
                    case 3:
                    case 4:
                        if (r & 1) {
                            OccWake(i);
                        }
                        break;
                    case 2:
                        if (r & 1) {
                            OccWake(i);
                        }
                        break;
                    }
                }
            }
        }
    }
}

/* the kind's preparation, when the first delay starts */
void OccCallBegin(OccEntry *o) {
    OccFunc func = occBeginTable[o->kind];

    if (func != NULL) {
        func(o);
    }
}

/* the kind's clean-up, and back to sleep */
void OccEnd(OccEntry *o) {
    OccFunc func = occEndTable[o->kind];

    if (func != NULL) {
        func(o);
    }
    o->state = OCC_STATE_ASLEEP;
    o->flags &= ~(OCC_FLAG_RUNNING | OCC_FLAG_STOPPING);
}

void OccCallForwardStart(OccEntry *o) {
    OccFunc func = occForwardStartTable[o->kind];

    if (func != NULL) {
        func(o);
    }
}

void OccCallForward(OccEntry *o) {
    OccFunc func = occForwardTable[o->kind];

    if (func != NULL) {
        func(o);
    }
}

void OccCallBackwardStart(OccEntry *o) {
    OccFunc func = occBackwardStartTable[o->kind];

    if (func != NULL) {
        func(o);
    }
}

/* A kind without a backward handler just stops. */
void OccCallBackward(OccEntry *o) {
    OccFunc func = occBackwardTable[o->kind];

    if (func == NULL) {
        o->state = OCC_STATE_ASLEEP;
        o->flags &= ~(OCC_FLAG_RUNNING | OCC_FLAG_STOPPING);
        return;
    }
    func(o);
}

/* starts an occasion that sleeps */
void OccWake(s16 index) {
    if (index >= 0 && index < occTable->count) {
        if (occTable->items[index].state == OCC_STATE_ASLEEP) {
            occTable->items[index].state = OCC_STATE_WOKEN;
            occTable->items[index].flags |= OCC_FLAG_RUNNING;
        }
    }
}

/* lets a looping occasion finish this run */
void OccStopLoop(s16 index) {
    u16 flags;

    if (index >= 0 && index < occTable->count) {
        flags = occTable->items[index].flags;
        if (flags & OCC_FLAG_RUNNING) {
            occTable->items[index].flags = flags | OCC_FLAG_STOPPING;
        }
    }
}

/* stops a running occasion */
void OccSleep(s16 index) {
    u16 flags;

    if (index >= 0 && index < occTable->count) {
        flags = occTable->items[index].flags;
        if (flags & OCC_FLAG_RUNNING) {
            occTable->items[index].state = OCC_STATE_ASLEEP;
            occTable->items[index].flags = flags & ~OCC_FLAG_RUNNING;
        }
    }
}

s32 OccIsSleeping(s16 index) {
    if (index < occTable->count) {
        return occTable->items[index].state == OCC_STATE_ASLEEP;
    }
    return -1;
}

s32 OccIsActive(s16 i) {
    if (i < occTable->count) {
        if (occTable->items[i].flags & OCC_FLAG_RUNNING) {
            return 1;
        }
    }
    return 0;
}

s16 OccGetState(s16 index) {
    if (index < occTable->count) {
        return occTable->items[index].state;
    }
    return -1;
}

s32 OccStubReturn0(void) {
    return 0;
}

void OccWakeById(s16 id) {
    s32 i;

    for (i = 0; i < occTable->count; i++) {
        if (occTable->items[i].id == id) {
            OccWake(i);
            break;
        }
    }
}

/* goes to another map, through the map jump occasion id if there is one, for its fade */
s32 OccMapJumpRequest(s32 id, s32 mapNo, s32 entrance) {
    OccEntry *o;
    OccMapJump *args;

    if (id == 0) {
        FieldMapRequest(mapNo, entrance);
        return -1;
    }
    o = OccFindById(id);
    if (o->kind != OCC_KIND_MAP_JUMP) {
        return -1;
    }
    args = &o->params.mapJump;
    args->entrance = entrance;
    args->map = mapNo;
    /* matching quirk: the entry is passed along as a second argument */
    ((void (*)(s16, OccEntry *))OccWakeById)(id, o);
    return 0;
}

/* lets the moved parts or objects have a position */
void OccMoveBegin(OccEntry *obj) {
    OccTween *s = &obj->params.tween;
    FieldActorModel *e;
    FieldModelPart *part;
    FieldActorModel *e2;
    s32 i;

    if (s->target == 0) {
        if (obj->flags & OCC_OPTION_1) {
            e = FldObjGet(s->id);
            if (e != NULL) {
                for (i = s->part; i <= s->last; i++) {
                    part = ChrModelFindPart(e, i);
                    if (part != NULL) {
                        part->flags &= ~MODEL_UNIT_POS;
                    }
                }
            }
        } else {
            for (i = 0; i < s->last + 1; i++) {
                e2 = FldObjGet(s->id + i);
                if (e2 != NULL) {
                    e2->flags &= ~MODEL_UNIT_POS;
                }
            }
        }
    }
}

/* the areas moved are no longer moving */
void OccMoveEnd(OccEntry *o) {
    OccMove *p = &o->params.move;
    s32 i;

    if (p->target == 1) {
        for (i = 0; i <= p->last; i++) {
            EvtArea *area = EvtAreaGet(p->id + i);

            if (area != NULL) {
                EvtAreaClearMove(area);
            }
        }
    }
}

/* lets the turned parts or objects have an angle */
void OccRotateBegin(OccEntry *obj) {
    OccTween *s = &obj->params.tween;
    FieldActorModel *e;
    FieldModelPart *part;
    FieldActorModel *e2;
    s32 i;

    if (s->target == 0) {
        if (obj->flags & OCC_OPTION_1) {
            e = FldObjGet(s->id);
            if (e != NULL) {
                for (i = s->part; i <= s->last; i++) {
                    part = ChrModelFindPart(e, i);
                    if (part != NULL) {
                        part->flags &= ~MODEL_UNIT_ANG;
                    }
                }
            }
        } else {
            for (i = 0; i < s->last + 1; i++) {
                e2 = FldObjGet(s->id + i);
                if (e2 != NULL) {
                    e2->flags &= ~MODEL_UNIT_ANG;
                }
            }
        }
    }
}

/* lets the scaled parts or objects have a scale */
void OccScaleBegin(OccEntry *obj) {
    OccTween *s = &obj->params.tween;
    FieldActorModel *e;
    FieldModelPart *part;
    FieldActorModel *e2;
    s32 i;

    if (s->target == 0) {
        if (obj->flags & OCC_OPTION_1) {
            e = FldObjGet(s->id);
            if (e != NULL) {
                for (i = s->part; i <= s->last; i++) {
                    part = ChrModelFindPart(e, i);
                    if (part != NULL) {
                        part->flags &= ~MODEL_UNIT_SCL;
                    }
                }
            }
        } else {
            for (i = 0; i < s->last + 1; i++) {
                e2 = FldObjGet(s->id + i);
                if (e2 != NULL) {
                    e2->flags &= ~MODEL_UNIT_SCL;
                }
            }
        }
    }
}

/* the area that ran the path is no longer moving */
void OccPathEnd(OccEntry *o) {
    OccPath *p = &o->params.path;

    if (p->target == 1) {
        EvtArea *area = EvtAreaGet(p->id);

        if (area != NULL) {
            EvtAreaClearMove(area);
        }
    }
}

/* lets the pair of parts have the value the occasion changes */
void OccPartPairBegin(OccEntry *obj) {
    OccPartPair *s = &obj->params.partPair;
    FieldModelPart *list[2];
    FieldActorModel *e;
    FieldModelPart *e2;
    s32 i;

    e = FldObjGet(s->id);
    if (e != NULL) {
        for (i = 0; i < 2; i++) {
            if (s->part[i] != 0) {
                e2 = list[i] = ChrModelFindPart(e, s->part[i]);
                if (e2 != NULL) {
                    switch (s->mode) {
                    case OCC_PAIR_ANGLE:
                        e2->flags &= ~MODEL_UNIT_ANG;
                        break;
                    case OCC_PAIR_POSITION:
                        e2->flags &= ~MODEL_UNIT_POS;
                        break;
                    case OCC_PAIR_SCALE:
                        e2->flags &= ~MODEL_UNIT_SCL;
                        break;
                    }
                }
            }
        }
    }
}

/* lets the shaken part have an angle */
void OccShakeBegin(OccEntry *o) {
    OccShake *p = &o->params.shake;
    FieldActorModel *model = FldObjGet(p->id);

    if (model != NULL && p->part != 0) {
        FieldModelPart *part = ChrModelFindPart(model, p->part);

        part->flags &= ~MODEL_UNIT_ANG;
    }
}
