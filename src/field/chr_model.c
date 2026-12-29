/*
 * Character models: their nodes' placement and lights, motions, and drawing a
 * model tree.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "field_gph.h"
#include "ninja.h"
#include "field_node.h"

#pragma cc 991111-01
#define fabsf __builtin_fabsf
#define NJM_RAD_TO_ANG(n) ((n) * 65536.0 / (2.0 * 3.141592))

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
} S2156E8_arg0;

typedef struct S2167F8 {
    s32 unk0;
    s32 flags;
    u8 pad8[0x28];
    struct S2167F8 *child;
    struct S2167F8 *next;
} S2167F8;

typedef struct {
    s32 *data;
    s32 unk4;
    u16 flags;
    u16 info;
} CnkMotion;

typedef struct {
    NJS_VECTOR position;
    s32 angle[3];
} JointPose;

typedef struct {
    u8 pad0[0xC];
    NJS_VECTOR pos;
    s32 ang[3];
    u8 pad24[0x20];
} Joint;

typedef struct {
    u8 pad0[0x2C];
    Joint *joints;
} ChrModel;

typedef struct {
    u8 pad0[0x30];
    void *unk30;
    void *unk34;
} S216C30_var_s0;

typedef struct {
    u8 pad0[0x44];
} ModelNode;

typedef struct {
    u16 id;
    u16 node;
} ModelPart;

typedef struct {
    ModelPart entries[1];
} ModelPartList;

typedef struct {
    u8 pad0[0x2C];
    ModelNode *nodes;
    u8 pad30[0x38];
    ModelPartList *parts;
} ChrModel2;

typedef struct {
    u8 pad0[0x32];
    u16 flags;
} S216CF0Obj;

typedef struct {
    s32 unk0;
    u32 count;
} S216CF0;

typedef struct {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
    s16 unk38;
    u8 pad3A[6];
    f32 frame;
} S216EC0;

typedef struct {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
    s16 unk38;
    u8 pad3A[6];
    f32 frame;
    f32 speed;
} S216EC02;

typedef struct {
    s32 id;
    s32 value;
    s32 unk8;
    s32 unkC;
} S216FB0;

typedef struct {
    u8 pad0[0xC];
    S216FB0 *tableC;
    S216FB0 *table10;
} S216FB0Set;

typedef struct {
    u8 pad0[0x3C];
    S216FB0Set *set;
} S216FB0Obj;

typedef struct {
    u8 pad0[0x34];
    u16 flags;
    u8 alpha;
} S2170A0;

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} ConstantMaterial;

typedef struct {
    s32 *data;
    s32 count;
    u16 flags;
    u16 info;
} CnkMotion2;

typedef struct {
    s32 id;
    CnkMotion2 *motion;
    void *shape;
} MotionEntry;

typedef struct {
    u8 pad0[4];
    s32 mask;
    f32 unk8[3];
    f32 unk14[3];
    f32 unk20[3];
    void *matrix;
    u8 pad30[2];
    u16 flags;
    u8 pad34[2];
    u8 active;
    u8 alpha;
    s16 motion;
    u8 pad3A[6];
    f32 frame;
    u8 pad44[0x10];
    f32 vec[3];
    f32 time;
    void *extra;
    u8 pad68[4];
    f32 colour[4];
    void *child;
} S217190;

typedef struct {
    u8 pad0[8];
    s32 unk8;
    f32 unkC[3];
    f32 unk18;
} S217490;

typedef struct {
    u8 pad0[0xC];
    u8 unkC[0xC];
    u8 unk18[0xC];
    u8 unk24[0xC];
} S2177A0;

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
} S217BA8_arg0;

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
} S217BC0_arg0;

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
} S217BE0_arg0;

typedef struct {
    f32 unk0;
} S217BE0_arg1;

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
} S217C00_arg0;

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
} S217C10_arg0;

typedef struct {
    u8 pad0[0x3C];
    f32 unk3C;
    f32 unk40;
} S217C30_arg0;

typedef struct {
    u8 pad0[0x3C];
    f32 unk3C;
    f32 unk40;
} S217C40_arg0;

typedef struct {
    u8 pad0[0x34];
    f32 unk34;
    f32 unk38;
} S217C58_arg0;

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
    f32 unk20;
} S217C68_arg0;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
} S217C78_arg0;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S217C98_arg0;

typedef struct {
    f32 unk0;
} S217C98_arg1;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S217CB8_arg0;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S217CC8_arg0;

typedef struct {
    u8 pad0[0x3];
    u8 unk3;
} S217CE8_arg0;

extern s8 gModelMotionInterp;
extern f32 gChrPartQuat[4];
extern u8 gFieldNodeScaleDepth;
extern u8 gModelColorOverride;
extern s8 gFieldNodeCullEnabled;
extern u8 gModelLightMode;
extern s8 gModelPointLightResult;
extern u8 gModelLightDimStep;
extern s8 gModelMotionElements;
extern s32 gModelMotionData;
extern s32 gModelMotionType;
extern f32 gModelOverrideIntensity;
extern f32 gModelOverrideColorR;
extern f32 gModelOverrideColorG;
extern f32 gModelOverrideColorB;
extern s32 gFieldNodeShapeActive;
extern s32 gDrawObjects;
extern s32 (*gFieldNodeCullFuncs[2])(f32 *, f32);
extern void func_002148B0(void *);
extern void MtxLoad();
extern void MtxTranslateVec();
extern void MtxRotateVec();
extern void MtxScaleV();
extern u8 FldPointLightCollect(f32 *, f32);
extern void FldPointLightApplyChr(void);
extern s16 gFieldNodeDrawMode;
extern FieldNode *gFieldNodeCurrent;
extern f32 gFieldNodeScrollU;
extern f32 gFieldNodeScrollV;
extern void ModelUvScroll(void *, f32, f32);
extern void ModelDrawChunks(FieldNodeModel *);
extern s32 gFieldNodeShapeBuffer;

s32 ChrModelGetMotion(S216FB0Obj *arg0, s32 arg1);
void FieldNodeDraw(FieldNode *node);
void ModelDrawNode(s32 arg);

s32 DrawTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirDraw(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirDraw(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirDraw(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWDraw(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Draw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDraw(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterDraw(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDraw(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossDraw(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotDraw(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisDraw(f32 *in, f32 *out) {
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

void ObjMoveToDraw(Mover *m, f32 *pos) {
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

void ObjMoveToXYZDraw(S2156E8_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 temp_f1;
    f32 temp_f2;
    temp_f1 = fparg0 - (arg0->unk8);
    arg0->unk4C = (f32) (fparg1 - (arg0->unkC));
    temp_f2 = arg0->unk10;
    arg0->unk50 = (f32) (fparg2 - temp_f2);
    arg0->unk10 = fparg2;
    arg0->unk8 = fparg0;
    arg0->unkC = fparg1;
    arg0->unk48 = temp_f1;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationDraw(FieldObj *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjSetRotationXYZDraw(FieldObj *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleDraw(FieldObj *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleDraw(FieldObj *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZDraw(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionDraw(FieldObj *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZDraw(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationDraw(FieldObj *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetRotationXYZDraw(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleDraw(FieldObj *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleDraw(FieldObj *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZDraw(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateDraw(FieldObj *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZDraw(FieldObj *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitDraw(FieldObj *object, f32 *center, f32 *degrees) {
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

void ObjScaleByDraw(FieldObj *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZDraw(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetAlphaDraw(FieldObj2 *object, s8 alpha) {
    object->alpha = alpha;
}

void ChrObjGetAlphaDraw(FieldObj2 *object, s32 *alpha) {
    *alpha = object->alpha;
}

void ChrObjSetPositionDraw(FieldObj2 *object, f32 *pos) {
    object->pos[0] = pos[0];
    object->pos[1] = pos[1];
    object->pos[2] = pos[2];
}

void ChrObjSetPositionXYZDraw(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ChrObjSetRotationDraw(FieldObj2 *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ChrObjSetRotationXYZDraw(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ChrObjSetAngleDraw(FieldObj2 *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ChrObjSetScaleDraw(FieldObj2 *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ChrObjSetScaleXYZDraw(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ChrObjGetPositionDraw(FieldObj2 *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ChrObjGetPositionXYZDraw(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ChrObjGetRotationDraw(FieldObj2 *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetRotationXYZDraw(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetAngleDraw(FieldObj2 *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ChrObjGetScaleDraw(FieldObj2 *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ChrObjGetScaleXYZDraw(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ChrObjTranslateDraw(FieldObj2 *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ChrObjTranslateXYZDraw(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ChrObjOrbitDraw(FieldObj2 *object, f32 *center, f32 *degrees) {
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

void ChrObjScaleByDraw(FieldObj2 *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ChrObjScaleByXYZDraw(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetMotionDraw(FieldObj2 *object, s16 motion, f32 frame) {
    object->motion = motion;
    object->frame = frame;
}

void ChrObjSetMotionNumberDraw(FieldObj2 *object, s16 motion) {
    object->motion = motion;
}

f32 ChrObjGetMotionFrameDraw(FieldObj2 *object) {
    return object->frame;
}

void ChrObjSetMotionFrameDraw(FieldObj2 *object, f32 frame) {
    object->frame = frame;
}

/* holds the motion on its last frame */
void ChrObjMotionHoldEndDraw(FieldObj2 *object) {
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

f32 ChrObjMotionLastFrameDraw(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ChrObjSetFlagsDraw(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->flags |= flags;
    } else {
        object->flags &= ~flags;
    }
}

void ChrObjSetFlags2Draw(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->motion |= flags;
    } else {
        object->motion &= ~flags;
    }
}

void ChrModelDisableNodeMotion(S2167F8 *node) {
    do {
        node->flags |= 0xC0;
        if (node->child != 0) {
            ChrModelDisableNodeMotion(node->child);
        }
        node = node->next;
    } while (node != 0);
}

s32 ChrModelGetPartXform(ChrModel *model, s32 joint, s32 id, JointPose *pose, f32 frame) {
    CnkMotion *motion;
    s32 *data;
    Joint *node;
    s32 *angle;
    s32 i;
    s32 count;
    s32 flags;
    f32 length;
    f32 x;
    f32 y;
    f32 z;

    motion = ChrModelGetMotion(model, id);
    if (motion == NULL) {
        return 0;
    }
    node = model->joints;
    (*(void (**)(CnkMotion *, f32)) njSetCnkMotionSlot)(motion, frame);
    angle = pose->angle;
    count = motion->info & 0xF;
    data = motion->data;
    flags = motion->flags;
    gModelMotionInterp = (motion->info >> 6) & 3;
    for (i = 0; i != joint; i++) {
        node++;
        data += count * 2;
        njCnkNextMotionNode();
    }
    if (flags & 1) {
        if (*data++ != 0) {
            njGetCnkMotionPosition(pose, gModelMotionInterp);
        } else {
            pose->position.x = node->pos.x;
            pose->position.y = node->pos.y;
            pose->position.z = node->pos.z;
        }
    }
    if (flags & 2) {
        if (*data++ != 0) {
            njGetCnkMotionRotate(angle, gModelMotionInterp);
        } else {
            *angle++ = node->ang[0];
            *angle++ = node->ang[1];
            *angle = node->ang[2];
            angle -= 2;
        }
    }
    if (flags & 0x2000) {
        if (*data != 0) {
            (*(void (**)(f32 *, s32)) njGetCnkMotionQuaternionSlot)(gChrPartQuat, 0);
            length = acosf(gChrPartQuat[0]);
            x = gChrPartQuat[1] / sinf(length);
            y = gChrPartQuat[2] / sinf(length);
            z = gChrPartQuat[3] / sinf(length);
            length += length;
            do {
                if (fabsf(x) >= 0.99f) {
                    if (x < 0.0f) {
                        length = -length;
                    }
                    *angle++ = NJM_RAD_TO_ANG(length);
                    angle[0] = 0;
                    angle[1] = 0;
                    break;
                }
                if (fabsf(y) >= 0.99f) {
                    if (y < 0.0f) {
                        length = -length;
                    }
                    *angle++ = 0;
                    angle[0] = NJM_RAD_TO_ANG(length);
                    angle[1] = 0;
                    break;
                }
                if (fabsf(z) >= 0.99f) {
                    if (z < 0.0f) {
                        length = -length;
                    }
                    *angle++ = 0;
                    *angle++ = 0;
                    *angle = NJM_RAD_TO_ANG(length);
                    break;
                }
                *angle++ = 0;
                angle[0] = 0;
                angle[1] = 0;
            } while (0);
        } else {
            *angle++ = node->ang[0];
            angle[0] = node->ang[1];
            angle[1] = node->ang[2];
        }
    }
    return 0;
}

s32 ChrModelCountParts(void *arg0) {
    s32 var_s1;
    void *temp_a0;
    S216C30_var_s0 *var_s0;

    var_s1 = 0;
    var_s0 = arg0;
    if (var_s0 == 0) {
        return 0;
    }
    do {
        temp_a0 = var_s0->unk30;
        if (temp_a0 != 0) {
            var_s1 += ChrModelCountParts(temp_a0);
        }
        var_s0 = var_s0->unk34;
        var_s1 += 1;
    } while (var_s0 != 0);
    return var_s1;
}

/* the node of the part with this id; the list ends with id 0 */
ModelNode *ChrModelFindPart(ChrModel2 *model, s32 id) {
    ModelPartList *parts = model->parts;
    s32 i;

    if (parts == NULL) {
        return NULL;
    }
    for (i = 0;; i++) {
        if (parts->entries[i].id == id) {
            return &model->nodes[parts->entries[i].node];
        }
        if (parts->entries[i].id == 0) {
            return NULL;
        }
    }
}

f32 ChrModelMotionLastFrame(S216CF0Obj *arg0, s32 arg1) {
    S216CF0 *e;

    if (arg0 == 0) {
        return 0.0f;
    }
    e = ChrModelGetMotion(arg0, arg1);
    if (e == 0) {
        return 0.0f;
    }
    if (arg0->flags & 0x800) {
        return e->count - 2;
    }
    return e->count - 1;
}

s32 ChrMotIsEnd(S216EC0 *obj) {
    S216CF0 *e;
    f32 frame;

    if (obj != 0) {
        e = ChrModelGetMotion(obj, obj->unk38);
        if (e == 0) {
            return 1;
        }
        frame = obj->frame;
        if (frame + 2.0f < e->count) {
            return 0;
        }
        if (obj->flags & 0x800) {
            if (frame + 2.0f == e->count) {
                return 1;
            }
        } else {
            if (frame + 1.0f == e->count) {
                return 1;
            }
        }
        return 0;
    }
}

void ChrMotUpdate(S216EC02 *obj) {
    S216CF0 *e;
    f32 frame;
    f32 speed;
    f32 end;
    s32 flags;

    if (obj != 0 && (flags = obj->flags, flags & 0x400) && (flags & 0x1000)) if (!(flags & 0x100)) {
        e = ChrModelGetMotion(obj, obj->unk38);
        if (e != 0) {
            frame = obj->frame;
            speed = obj->speed;
            end = e->count - 1;
            if (frame < 0.0f) {
                obj->frame = 0.0f;
            } else if (obj->flags & 0x800) {
                frame += speed;
                if (end <= frame) {
                    obj->frame = 0.0f;
                } else {
                    obj->frame = frame;
                }
            } else {
                if (end <= frame) {
                    obj->frame = end;
                } else {
                    obj->frame = frame + speed;
                }
            }
        }
    }
}

s32 ChrModelGetMotion(S216FB0Obj *arg0, s32 arg1) {
    S216FB0 *t;
    s32 i;

    if (arg0 == 0 || (t = !(arg1 & 0x80) ? arg0->set->tableC : arg0->set->table10) == 0) {
        return 0;
    }
    for (i = 0; t[i].id != 0; i++) {
        if (t[i].id == (arg1 & 0x7F)) {
            return t[i].value;
        }
    }
    return 0;
}

S216FB0 *ChrModelFindMotion(S216FB0Obj *arg0, s32 arg1) {
    S216FB0 *t;
    s32 i;

    if (arg0 == 0 || (t = !(arg1 & 0x80) ? arg0->set->tableC : arg0->set->table10) == 0) {
        return 0;
    }
    for (i = 0; t[i].id != 0; i++) {
        if (t[i].id == (arg1 & 0x7F)) {
            return &t[i];
        }
    }
    return 0;
}

void ChrModelAlphaSet(S2170A0 *obj) {
    ConstantMaterial color;
    f32 alpha;
    s32 mode;

    if (obj->alpha == 0xFF) {
        njControl3D(**(s32 **) 0x102034 & ~0x830);
    } else {
        alpha = obj->alpha / 255.0f;
        if (obj->flags & 1) {
            mode = 0x810;
            color.r = 0.0f;
            color.g = 0.0f;
            color.b = 0.0f;
            color.a = alpha;
        } else {
            mode = 0x820;
            color.a = alpha - 1.0f;
            color.r = 0.0f;
            color.g = 0.0f;
            color.b = 0.0f;
        }
        njControl3D(**(s32 **) 0x102034 | mode);
        njSetConstantAttr(0xFFFFFFFF, 0x800);
        njSetConstantMaterial(&color);
    }
}

void ChrModelDraw(S217190 *obj) {
    MotionEntry *entry;
    CnkMotion2 *motion;
    void *shape;
    s32 mask;
    u16 flags;
    s32 found;
    s32 mode;

    mask = obj->mask;
    if ((mask & 8) || obj->active == 0) {
        return;
    }
    {
        ChrModelAlphaSet((S2170A0 *) obj);
        func_002148B0(obj->matrix);
        flags = obj->flags;
        njPushMatrixEx();
        gModelLightDimStep = obj->alpha;
        gModelLightMode = (obj->flags >> 3) & 3;
        gModelColorOverride = 0;
        if (flags & 0x40) {
            gModelColorOverride = 1;
            gModelOverrideIntensity = obj->colour[0];
            gModelOverrideColorR = obj->colour[1];
            gModelOverrideColorG = obj->colour[2];
            gModelOverrideColorB = obj->colour[3];
        }
        if (obj->extra != NULL) {
            njSetTexture(obj->extra);
        }
        if (flags & 0x80) {
            MtxLoad(obj->child);
        }
        if (!(mask & 1)) {
            MtxTranslateVec(obj->unk8);
        }
        if (!(mask & 2)) {
            MtxRotateVec(obj->unk14);
        }
        if (!(mask & 4)) {
            gFieldNodeScaleDepth = 1;
            MtxScaleV(obj->unk20);
        }
        found = 0;
        if (flags & 0x400) {
            entry = ChrModelFindMotion(obj, obj->motion);
            if (entry != NULL) {
                found = 1;
                motion = entry->motion;
                shape = entry->shape;
            }
        }
        do {
            if (flags & 2) {
                mode = 2;
            draw:
                gDrawObjects++;
                gFieldNodeCullEnabled = 1;
                if (mode == 2) {
                    gFieldNodeCullEnabled = 0;
                }
                gModelPointLightResult = FldPointLightCollect(obj->vec, obj->time);
                FldPointLightApplyChr();
                func_002148B0(obj->matrix);
                if (!found) {
                    FieldNodeDraw(obj->matrix);
                    goto out;
                }
                gModelMotionData = (s32) motion->data;
                gModelMotionType = motion->flags;
                gModelMotionElements = motion->info & 0xF;
                gModelMotionInterp = (motion->info >> 6) & 3;
                (*(void (**)(void *, f32)) njSetCnkMotionSlot)(motion, obj->frame);
                gFieldNodeShapeActive = 0;
                if (shape != NULL) {
                    gFieldNodeShapeActive = 1;
                    (*(void (**)(void *, f32, s32)) njCnkSetShapeMotionSlot)(shape, obj->frame, 0x29);
                }
                ModelDrawNode(obj->matrix);
            } else if (!(obj->time <= 0.0f)) {
                mode = gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](obj->vec, obj->time);
                if (mode != 0)
                    goto draw;
            }
        } while (0);
    out:;
        njPopMatrixEx();
        gFieldNodeScaleDepth = 0;
    }
}

void FieldNodeDrawCulled(FieldNode *node) {
    if (gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](node->pos, *(f32 *) &node->angle[0]) != 0) {
        FieldNodeDraw(node->u.link);
    }
}

void FieldNodeDraw(FieldNode *node) {
    FieldNodeModel *model;
    s32 skip;
    s32 pushed;
    do {
        if (node->flags & FIELD_NODE_BOUNDS) {
            FieldNodeDrawCulled(node);
            break;
        }
        func_002148B0((u8 *) node->pos + 4);
        pushed = 0;
        gFieldNodeCurrent = node;
        njPushMatrixEx();
        skip = node->state;
        gFieldNodeDrawMode = node->command;
        if (!(skip & 1)) {
            MtxTranslateVec(node->pos);
        }
        if (!(skip & 2)) {
            MtxRotateVec(node->angle);
        }
        if (!(skip & 4)) {
            gFieldNodeScaleDepth++;
            pushed = 1;
            MtxScaleV(node->scale);
        }
        {
            f32 u = node->scrollU;
            f32 v = node->scrollV;
            gFieldNodeScrollU = u;
            gFieldNodeScrollV = v;
        }
        if (((u16) gFieldNodeDrawMode) & 0x80) {
            if (node->u.model != 0 && node->u.model->keys != 0) {
                ModelUvScroll(node->u.model->keys, gFieldNodeScrollU, gFieldNodeScrollV);
            }
        }
        model = node->u.model;
        do {
            if ((!(skip & 8)) && (model != 0)) {
                if (((model->radius == 0.0f) || (gFieldNodeCullEnabled == 0)) || (gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](model->centre, model->radius) != 0)) {
                    s32 command = (s16) gFieldNodeDrawMode;
                    if (((command == 0x2A) || (command == 0x3A)) || (command == 0x22)) {
                        njControl3D(0x40200000);
                        ModelDrawChunks(model);
                        njControl3D(0x40200000);
                    } else {
                        ModelDrawChunks(model);
                    }
                }
            }
        }
        while (0);      /* matching quirk */
        do {
        }
        while (0);      /* matching quirk */
        if ((!(skip & 0x10)) && (node->child != 0)) {
            FieldNodeDraw(node->child);
        }
        gFieldNodeScaleDepth -= pushed;
        (*((s32 (**)(void)) njPopMatrixExSlot))();
        node = node->next;
    }
    while (node != 0);
}

void ModelDrawNodeChecked(S217490 *arg0) {
    if (gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](arg0->unkC, arg0->unk18) != 0) {
        ModelDrawNode(arg0->unk8);
    }
}

void ModelNodeApplyTransform(S2177A0 *obj, s32 mask, s32 *args) {
    s32 v[4];
    void *p;
    s32 mode = gModelMotionInterp;

    if (mask & 1) {
        p = obj->unkC;
        if (*args++ != 0) {
            njGetCnkMotionPosition(v, mode);
            p = v;
        }
        MtxTranslateVec(p);
    }
    if (mask & 2) {
        p = obj->unk18;
        if (*args++ != 0) {
            njGetCnkMotionRotate(v, mode);
            p = v;
        }
        MtxRotateVec(p);
    }
    if (mask & 0x2000) {
        if (*args++ != 0) {
            njGetCnkMotionQuaternion(gChrPartQuat, 0);
            njQuaternion(gChrPartQuat);
        } else {
            MtxRotateVec(obj->unk18);
        }
    }
    if (mask & 4) {
        p = obj->unk24;
        if (*args != 0) {
            njGetCnkMotionScale(v, mode);
            p = v;
        }
        MtxScaleV(p);
    }
}

void ModelDrawNode(s32 arg) {
    FieldNode *node = (FieldNode *) arg;
    u32 mask;
    FieldNodeModel *model;
    s32 saved;
    do {
        if (node->flags & 0x1000) {
            ModelDrawNodeChecked((S217490 *) node);
            return;
        }
        func_002148B0(&node->pos[1]);
        (*((void (**)(void)) njPushMatrixExSlot))();
        mask = node->state;
        gFieldNodeCurrent = node;
        gFieldNodeDrawMode = node->command;
        if (mask & 0x40) {
            if (!(mask & 1)) {
                MtxTranslateVec(node->pos);
            }
            if (!(mask & 2)) {
                MtxRotateVec(node->angle);
            }
            if (!(mask & 4)) {
                MtxScaleV(node->scale);
            }
            model = node->u.model;
        } else {
            ModelNodeApplyTransform((S2177A0 *) node, gModelMotionType, gModelMotionData);
            njCnkNextMotionNode();
            gModelMotionData += gModelMotionElements * 8;
            do {
            } while (0);
            model = node->u.model;
        }
        saved = 0;
        do {
            if ((gFieldNodeShapeActive != 0) && (!(mask & 0x80))) {
                if (func_00257398(&node->state, gFieldNodeShapeBuffer, 0) != 0) {
                    saved = model->shape;
                    model->shape = gFieldNodeShapeBuffer;
                }
            }
        }
        while (0); /* matching quirk */
        gFieldNodeScrollU = node->scrollU;
        gFieldNodeScrollV = node->scrollV;
        if (((u16) gFieldNodeDrawMode) & 0x80) {
            if ((model != 0) && (model->keys != 0)) {
                ModelUvScroll(node->u.model->keys, node->scrollU, node->scrollV);
            }
        }
        if (!(mask & 8)) {
            if (model != 0) {
                do {
                    if (((model->radius == 0.0f) || (gFieldNodeCullEnabled == 0)) || (gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](model->centre, model->radius) != 0)) {
                        if (gFieldNodeDrawMode == 0x2A) {
                            njControl3D(0x40200000);
                            ModelDrawChunks(model);
                            njControl3D(0x40200000);
                        } else {
                            ModelDrawChunks(model);
                        }
                    }
                }
                while (0); /* matching quirk */
            }
        }
        if (saved != 0) {
            model->shape = saved;
        }
        if ((!(mask & 0x10)) && (node->child != 0)) {
            ModelDrawNode((s32) node->child);
        }
        njPopMatrixEx();
        node = node->next;
    }
    while (node != 0);
}

void LightSetColorDraw(S217BA8_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk28 = fparg0;
    arg0->unk2C = fparg1;
    arg0->unk30 = fparg2;
}

void func_00217BB8(void) {
}

void LightSetDirectionDraw(S217BC0_arg0 *arg0, void *arg1) {
    u8 *new_var2; /* matching quirk */
    int temp_new;
    new_var2 = (u8 *) arg1;
    arg0->unk10 = (f32) (*((f32 *) (new_var2 + 0)));
    temp_new = new_var2 + 4;
    new_var2 = (u8 *) (arg1 + 4);
  do { arg0->unk14 = (f32) (*((f32 *) temp_new)); } while (0); /* matching quirk */
    *((f32 *) (((u8 *) (*(&arg0))) + 0x18)) = (f32) (*((f32 *) (new_var2 + 4)));
}

unsigned long long LightGetDirectionDraw(S217BE0_arg0 *arg0, S217BE0_arg1 *arg1) {
    arg1->unk0 = (f32) (arg0->unk10);
    arg1 = ((u8 *) arg1) + 0x4;
    *((f32 *) arg1) = (f32) (arg0->unk14);
    *((f32 *) (((u8 *) ((u8 *) arg1 + 0x2)) + 0x2)) = (f32) (arg0->unk18);
}

void LightSetDirectionXYZDraw(S217C00_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk10 = fparg0;
    arg0->unk14 = fparg1;
    arg0->unk18 = fparg2;
}

void LightGetDirectionXYZDraw(S217C10_arg0 *arg0, f32 *arg1) {
    *arg1 = arg0->unk10;
    *arg1 = arg0->unk14;
    *arg1 = arg0->unk18;
}

void LightSetIntensityDraw(S217C30_arg0 *arg0, f32 fparg0, f32 fparg1) {
    arg0->unk3C = fparg0;
    arg0->unk40 = fparg1;
}

void LightGetIntensityDraw(S217C40_arg0 *arg0, f32 *arg1, f32 *arg2) {
    *arg1 = arg0->unk3C;
    *arg2 = arg0->unk40;
}

void LightSetAngleDraw(S217C58_arg0 *arg0, f32 fparg0, f32 fparg1) {
    arg0->unk34 = fparg0;
    arg0->unk38 = fparg1;
}

void LightSetRangeDraw(S217C68_arg0 *arg0, f32 fparg0, f32 fparg1) {
    arg0->unk1C = fparg0;
    arg0->unk20 = fparg1;
}

void LightSetPositionDraw(S217C78_arg0 *arg0, void *arg1) {
    u8 *new_var2; /* matching quirk */
    int temp_new;
    new_var2 = (u8 *) arg1;
    arg0->unk4 = (f32) (*((f32 *) (new_var2 + 0)));
    temp_new = new_var2 + 4;
    new_var2 = (u8 *) (arg1 + 4);
  do { arg0->unk8 = (f32) (*((f32 *) temp_new)); } while (0); /* matching quirk */
    *((f32 *) (((u8 *) (*(&arg0))) + 0xC)) = (f32) (*((f32 *) (new_var2 + 4)));
}

void LightGetPositionDraw(S217C98_arg0 *arg0, S217C98_arg1 *arg1) {
    if (arg1) {
        arg1->unk0 = (f32) (arg0->unk4);
    } else {
        arg1->unk0 = (f32) (arg0->unk4);
    }
    arg1 = (u8 *) ((u8 *) arg1 + 4);
    do {
        arg1->unk0 = (f32) (arg0->unk8);
        *((f32 *) ((u8 *) arg1 + 4)) = (f32) (arg0->unkC);
    }
    while (0); /* matching quirk */
}

void LightSetPositionXYZDraw(S217CB8_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk4 = fparg0;
    arg0->unk8 = fparg1;
    arg0->unkC = fparg2;
}

void LightGetPositionXYZDraw(S217CC8_arg0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = arg0->unk4;
    *arg2 = arg0->unk8;
    *arg3 = arg0->unkC;
}

void LightOnDraw(S217CE8_arg0 *arg0) {
    arg0->unk3 = (u8) (arg0->unk3 | 1);
}

void LightOffDraw(S217CE8_arg0 *arg0) {
    arg0->unk3 = (u8) (arg0->unk3 & 0xFE);
}
