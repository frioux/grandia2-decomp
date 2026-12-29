/*
 * Textures swapped onto model parts (faces and the like), and the matrices of
 * a model's nodes.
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
} S21D688_arg0;

typedef struct {
    u8 pad0[0x32];
    u16 unk32;
    u8 pad34[0x48];
    void *unk7C;
} S21E940_arg2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S21E940_var_a1;

typedef struct {
    u8 pad0[0x32];
    u16 unk32;
    u8 pad34[0x48];
    s32 unk7C;
} S21E9D0_arg2;

typedef struct {
    u8 pad0[8];
    u8 unk8[0xC];
    u8 unk14[0xC];
    u8 unk20[0xC];
    void *child;
    u8 pad30[2];
    u16 flags;
    u8 pad34[4];
    s16 motion;
    u8 pad3A[6];
    f32 frame;
    u8 pad44[0x38];
    void *unk7C;
} S21EAC8Obj;

typedef struct {
    S21EAC8Obj *obj;
    s32 mask;
} S21EAC8Sub;

typedef struct S21EAC8 {
    s32 unk0;
    S21EAC8Sub *sub;
    void *target;
    s32 arg;
} S21EAC8;

typedef struct {
    s32 unk0;
    u8 pad4[4];
    u16 unk8;
    union {
        u16 half;
        u8 byte;
    } unkA;
} S21EAC8Motion;

/* a matrix a model part is drawn with while it has one of these */
typedef struct {
    s32 uses;
    s32 owner;
    s32 part;
    f32 matrix[16];
} PartTex;

typedef struct {
    s32 count;
    PartTex entries[20];
} PartTexTable;

extern ChrMotion *ChrModelGetMotion(void *, s16);
extern PartTexTable *gPartTexTable;
extern s32 ChrModelFindPart();
struct S21EAC8;
extern s8 gModelMotionInterp;
extern s32 gModelMotionData;
extern s32 gModelMotionType;
extern s8 gModelMotionElements;
extern void MtxLoad(void *);
extern s32 FieldNodeGetMatrix(void *, void *, void *);
extern void FieldNodeGetMotionMatrix(void *, void *, void *);

void PartTexInit(void);
void PartTexUpdate(S21EAC8 *node);

s32 PartTexTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirPartTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirPartTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirPartTex(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirPartTex(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirPartTex(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirPartTex(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointPartTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointPartTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWPartTex(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScalePartTex(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidPartTex(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddPartTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubPartTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulPartTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3PartTex(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyPartTex(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterPartTex(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizePartTex(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossPartTex(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotPartTex(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisPartTex(f32 *in, f32 *out) {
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

void ObjMoveToPartTex(Mover *m, f32 *pos) {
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

void ObjMoveToXYZPartTex(S21D688_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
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
void ObjSetRotationPartTex(FieldObj *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjSetRotationXYZPartTex(FieldObj *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAnglePartTex(FieldObj *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScalePartTex(FieldObj *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZPartTex(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionPartTex(FieldObj *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZPartTex(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationPartTex(FieldObj *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetRotationXYZPartTex(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAnglePartTex(FieldObj *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScalePartTex(FieldObj *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZPartTex(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslatePartTex(FieldObj *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZPartTex(FieldObj *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitPartTex(FieldObj *object, f32 *center, f32 *degrees) {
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

void ObjScaleByPartTex(FieldObj *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZPartTex(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetAlphaPartTex(FieldObj2 *object, s8 alpha) {
    object->alpha = alpha;
}

void ChrObjGetAlphaPartTex(FieldObj2 *object, s32 *alpha) {
    *alpha = object->alpha;
}

void ChrObjSetPositionPartTex(FieldObj2 *object, f32 *pos) {
    object->pos[0] = pos[0];
    object->pos[1] = pos[1];
    object->pos[2] = pos[2];
}

void ChrObjSetPositionXYZPartTex(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ChrObjSetRotationPartTex(FieldObj2 *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ChrObjSetRotationXYZPartTex(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ChrObjSetAnglePartTex(FieldObj2 *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ChrObjSetScalePartTex(FieldObj2 *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ChrObjSetScaleXYZPartTex(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ChrObjGetPositionPartTex(FieldObj2 *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ChrObjGetPositionXYZPartTex(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ChrObjGetRotationPartTex(FieldObj2 *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetRotationXYZPartTex(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetAnglePartTex(FieldObj2 *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ChrObjGetScalePartTex(FieldObj2 *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ChrObjGetScaleXYZPartTex(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ChrObjTranslatePartTex(FieldObj2 *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ChrObjTranslateXYZPartTex(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ChrObjOrbitPartTex(FieldObj2 *object, f32 *center, f32 *degrees) {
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

void ChrObjScaleByPartTex(FieldObj2 *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ChrObjScaleByXYZPartTex(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetMotionPartTex(FieldObj2 *object, s16 motion, f32 frame) {
    object->motion = motion;
    object->frame = frame;
}

void ChrObjSetMotionNumberPartTex(FieldObj2 *object, s16 motion) {
    object->motion = motion;
}

f32 ChrObjGetMotionFramePartTex(FieldObj2 *object) {
    return object->frame;
}

void ChrObjSetMotionFramePartTex(FieldObj2 *object, f32 frame) {
    object->frame = frame;
}

/* holds the motion on its last frame */
void ChrObjMotionHoldEndPartTex(FieldObj2 *object) {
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

f32 ChrObjMotionLastFramePartTex(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ChrObjSetFlagsPartTex(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->flags |= flags;
    } else {
        object->flags &= ~flags;
    }
}

void ChrObjSetFlags2PartTex(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->motion |= flags;
    } else {
        object->motion &= ~flags;
    }
}

/* Takes the table from the memory at `memory` and returns where the rest starts. */
void *PartTexAlloc(u32 memory) {
    u32 p = memory;
    PartTexTable *table;

    p = (p & 0x1F) ? (p & ~0x1F) + 0x20 : p;
    table = (PartTexTable *) p;
    gPartTexTable = table;
    p += sizeof(PartTexTable);
    table->count = 20;
    PartTexInit();
    return (void *) p;
}

void PartTexInit(void) {
    s32 *temp_a0;
    s32 *var_s0;
    s32 var_s1;
    var_s1 = 0x13;
    var_s0 = (s32 *) (((u8 *) gPartTexTable) + 4);
    do {
        *((s32 *) (((u8 *) var_s0) + 0)) = 0;
        temp_a0 = (s32 *) (((u8 *) var_s0) + 0xC);
        *((s32 *) (((u8 *) var_s0) + 4)) = 0;
        var_s1 -= 1;
        *((s32 *) (((u8 *) var_s0) + 8)) = 0;
        (*((s32 (**)(s32 *)) njUnitMatrixSlot))(temp_a0);
        var_s0 += 19;
    }
    while (var_s1 >= 0);
    gPartTexTable->count = 0x14;
}

PartTex *PartTexFindFree(void) {
    PartTexTable *table = gPartTexTable;
    s32 n = table->count;
    s32 i;

    for (i = 0; i < n; i++) {
        PartTex *entry = &table->entries[i];

        if (entry->uses == 0) {
            return entry;
        }
    }
    return 0;
}

PartTex *PartTexFind(s32 part) {
    PartTexTable *table = gPartTexTable;
    s32 n = table->count;
    s32 i;

    for (i = 0; i < n; i++) {
        PartTex *entry = &table->entries[i];

        if (entry->uses && entry->part == part) {
            return entry;
        }
    }
    return 0;
}

void PartTexRelease(s32 arg0) {
    s32 *var_v1;
    s32 temp_a2;
    s32 var_a1;
    temp_a2 = gPartTexTable->count;
    var_a1 = 0;
    if (temp_a2 > 0) {
        var_v1 = (s32 *) (((u8 *) gPartTexTable) + 4);
        loop_2:
        var_a1 += 1;
        if (arg0 == var_v1) {
            *((s32 *) (((u8 *) var_v1) + 8)) = 0;
            *((s32 *) (((u8 *) var_v1) + 0)) = 0;
            return;
        }
        var_v1 += 19;
        if (var_a1 >= temp_a2) {
        } else {
            goto loop_2;
        }
    }
}

void PartTexAttach(s32 arg0, s32 arg1, S21E940_arg2 *arg2) {
    s32 temp_v0;
    S21E940_var_a1 *var_a1;
    temp_v0 = ChrModelFindPart();
    if (temp_v0 != 0) {
        var_a1 = PartTexFind(temp_v0);
        if (var_a1 == 0) {
            var_a1 = PartTexFindFree();
        }
        var_a1->unk4 = arg0;
        var_a1->unk0 = (s32) ((var_a1->unk0) + 1);
        var_a1->unk8 = temp_v0;
        arg2->unk7C = (void *) ((u8 *) var_a1 + 0xC);
        arg2->unk32 = (u16) ((arg2->unk32) | 0x80);
    }
}

void PartTexDetach(s32 arg0, s32 arg1, S21E9D0_arg2 *arg2) {
    s32 *temp_v0_2;
    s32 temp_v0;
    s32 temp_v1;
    temp_v0 = ChrModelFindPart();
    if (temp_v0 != 0) {
        temp_v0_2 = PartTexFind(temp_v0);
        if (temp_v0_2 != 0) {
            temp_v1 = (*temp_v0_2) - 1;
            arg2->unk7C = 0;
            *temp_v0_2 = temp_v1;
            arg2->unk32 = (u16) ((arg2->unk32) & 0xFF7F);
            if (temp_v1 == 0) {
                PartTexRelease(temp_v0_2);
            }
        }
    }
}

void PartTexUpdateAll(void) {
    s32 *temp_a0;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s1;
    (*((s32 (**)()) njPushMatrixExSlot))();
    temp_v1 = gPartTexTable->count;
    if (temp_v1 > 0) {
        var_s1 = 4;
        var_s0 = temp_v1;
        do {
            temp_a0 = (s32 *) (((u8 *) gPartTexTable) + var_s1);
            if ((*temp_a0) != 0) {
                PartTexUpdate((struct S21EAC8 *)temp_a0);
            }
            var_s1 += 0x4C;
            var_s0 -= 1;
        }
        while (var_s0 != 0);
    }
    (*((s32 (**)()) njPopMatrixExSlot))();
}

void PartTexUpdate(S21EAC8 *node) {
    S21EAC8Obj *obj;
    S21EAC8Motion *motion;
    s32 mask;
    s32 found;

    obj = (S21EAC8Obj *)node->sub;
    mask = *(s32 *)((u8 *)obj + 4);
    if (obj->flags & 0x80) {
        MtxLoad(obj->unk7C);
    }
    njPushMatrixEx();
    mask = ~mask;
    if (mask & 1) {
        MtxTranslateVec(obj->unk8);
    }
    if (mask & 2) {
        MtxRotateVec(obj->unk14);
    }
    if (mask & 4) {
        MtxScaleV(obj->unk20);
    }
    found = 0;
    if (obj->flags & 0x400) {
        motion = ChrModelGetMotion(obj, obj->motion);
        found = motion != 0;
    }
    if (!found) {
        FieldNodeGetMatrix(obj->child, node->target, &node->arg);
    } else {
        gModelMotionInterp = (motion->unkA.half >> 6) & 3;
        gModelMotionData = motion->unk0;
        gModelMotionType = motion->unk8;
        gModelMotionElements = motion->unkA.byte & 0xF;
        njSetCnkMotion(motion, obj->frame);
        FieldNodeGetMotionMatrix(obj->child, node->target, &node->arg);
    }
    njPopMatrixEx();
}
