/*
 * A mini game played in lanes: a runner, targets to catch and hazards, with its
 * score.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "field_gph.h"
#include "field_pad.h"
#include "field_camera.h"

#pragma oldas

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
} S22E870_arg0;

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
} S22F980_arg0;

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
} S22F998_arg0;

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
} S22F9B8_arg0;

typedef struct {
    f32 unk0;
} S22F9B8_arg1;

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
} S22F9D8_arg0;

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
} S22F9E8_arg0;

typedef struct {
    u8 pad0[0x3C];
    f32 unk3C;
    f32 unk40;
} S22FA08_arg0;

typedef struct {
    u8 pad0[0x3C];
    f32 unk3C;
    f32 unk40;
} S22FA18_arg0;

typedef struct {
    u8 pad0[0x34];
    f32 unk34;
    f32 unk38;
} S22FA30_arg0;

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
    f32 unk20;
} S22FA40_arg0;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
} S22FA50_arg0;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S22FA70_arg0;

typedef struct {
    f32 unk0;
} S22FA70_arg1;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S22FA90_arg0;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S22FAA0_arg0;

typedef struct {
    u8 pad0[0x3];
    u8 unk3;
} S22FAC0_arg0;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    Vec pos;
} MiniBody;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 yaw;
    MiniBody *body;
} MiniActor;

typedef struct {
    s32 flags;
    f32 x;
    f32 target;
    f32 speed;
    s16 wait;
} LaneTarget;

typedef struct {
    f32 out;
    f32 outRange;
    f32 back;
    f32 backRange;
} S23B970;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    s32 color;
} QuadVert;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 h;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    s32 color;
} QuadDesc;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    u32 colour;
} S231788Vertex;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} S231998;

/* a part of the course's object model: a target, a thing caught, the hazard */
typedef struct {
    s32 unk0;
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
} LaneModel;

extern Motion *ChrModelGetMotion(void *, s16);
extern s32 ScriptVarRead(s32, s32);
extern s16 gLaneGameState;
extern s16 gLaneGameLevel;
extern s16 gLaneGameGoalByLevel[];
extern s32 gLaneGameStartQuad[];
extern s32 gLaneGameFinishQuad[];
extern s8 gCamTiltEnabled;
extern s16 gLaneGameResult;
extern Vec gLaneGameSavedPosition;
extern s32 gLaneGameSavedAngle;
extern s16 gLaneGameSecondsLeft;
extern s16 gLaneGameSecondFrames;
extern s16 gLaneGameScore;
extern s16 gLaneGameTimer;
extern MiniActor *gLaneGameRunner;
extern LaneTarget gLaneGameTargets[3];
extern LaneModel *gLaneGameTargetModels[3];
extern void FldMoveCmdGlobalAdd11(s32, s32);
extern s32 FldMoveCmdGlobalAdd12(s32, f32);
extern void ScriptVarWrite(s32, s32, s32);
extern s32 SndAlloc(s32);
extern s32 SndPlay(s32, s32);
extern s16 gLaneGameRunnerShake;
extern s16 gLaneGameRunnerDelay;
extern f32 gLaneGameRunnerZ;
extern s16 gLaneGameCatchPressTimer;
extern s16 gLaneGameRunnerAction;
extern s16 gLaneGameCatchPause;
extern s16 gLaneGameStepCount;
extern s16 gLaneGameLane;
extern LaneModel *gLaneGameItemModels[3];
extern S23B970 gLaneGameTargetSpeeds[];
extern S23B970 gLaneGameTargetWaits[];
extern void *FldPointLightFindById(s32);
extern s16 gLaneGameHazardState;
extern s16 gLaneGameHazardDelay;
extern LaneModel *gLaneGameHazard;
extern f32 gLaneGameHazardVelocity[3];
extern s16 gLaneGameDropWaits[];
extern s32 gLaneGameQuads;
extern MiniActor *PartyGetMemberById(s32);
extern LaneModel *FldObjFindById(s32);
extern LaneModel *ChrModelFindPart(LaneModel *, s32);

void LaneGamePlayerUpdate(void);
void LaneGameRunnerAct(void);
void LaneGameTargetsUpdate(void);
void LaneGameHazardUpdate(void);
void func_00231188(void);
void LaneGameDrawScore(void);
void LaneGameSetup(void);
f32 RandSpreadMiniGameDraw(f32 fparg0);
f32 RandScaleMiniGameDraw(f32 fparg0);
s32 LaneGameTryCatch(void);
void LaneGameQuadDraw(QuadDesc *q);
void DbgDrawTwoDigits(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void DbgDrawDigit(s32 x, s32 y, s32 digit, s32 mode);

s32 MiniGameDrawTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirMiniGameDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirMiniGameDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirMiniGameDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirMiniGameDraw(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirMiniGameDraw(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirMiniGameDraw(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointMiniGameDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointMiniGameDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWMiniGameDraw(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleMiniGameDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidMiniGameDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddMiniGameDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubMiniGameDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulMiniGameDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3MiniGameDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyMiniGameDraw(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterMiniGameDraw(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeMiniGameDraw(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossMiniGameDraw(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotMiniGameDraw(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisMiniGameDraw(f32 *in, f32 *out) {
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

void ObjMoveToMiniGameDraw(Mover *m, f32 *pos) {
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

void ObjMoveToXYZMiniGameDraw(S22E870_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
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
void ObjSetRotationMiniGameDraw(FieldObj *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjSetRotationXYZMiniGameDraw(FieldObj *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleMiniGameDraw(FieldObj *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleMiniGameDraw(FieldObj *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZMiniGameDraw(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionMiniGameDraw(FieldObj *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZMiniGameDraw(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationMiniGameDraw(FieldObj *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetRotationXYZMiniGameDraw(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleMiniGameDraw(FieldObj *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleMiniGameDraw(FieldObj *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZMiniGameDraw(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateMiniGameDraw(FieldObj *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZMiniGameDraw(FieldObj *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitMiniGameDraw(FieldObj *object, f32 *center, f32 *degrees) {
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

void ObjScaleByMiniGameDraw(FieldObj *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZMiniGameDraw(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetAlphaMiniGameDraw(FieldObj2 *object, s8 alpha) {
    object->alpha = alpha;
}

void ChrObjGetAlphaMiniGameDraw(FieldObj2 *object, s32 *alpha) {
    *alpha = object->alpha;
}

void ChrObjSetPositionMiniGameDraw(FieldObj2 *object, f32 *pos) {
    object->pos[0] = pos[0];
    object->pos[1] = pos[1];
    object->pos[2] = pos[2];
}

void ChrObjSetPositionXYZMiniGameDraw(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ChrObjSetRotationMiniGameDraw(FieldObj2 *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ChrObjSetRotationXYZMiniGameDraw(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ChrObjSetAngleMiniGameDraw(FieldObj2 *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ChrObjSetScaleMiniGameDraw(FieldObj2 *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ChrObjSetScaleXYZMiniGameDraw(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ChrObjGetPositionMiniGameDraw(FieldObj2 *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ChrObjGetPositionXYZMiniGameDraw(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ChrObjGetRotationMiniGameDraw(FieldObj2 *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetRotationXYZMiniGameDraw(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetAngleMiniGameDraw(FieldObj2 *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ChrObjGetScaleMiniGameDraw(FieldObj2 *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ChrObjGetScaleXYZMiniGameDraw(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ChrObjTranslateMiniGameDraw(FieldObj2 *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ChrObjTranslateXYZMiniGameDraw(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ChrObjOrbitMiniGameDraw(FieldObj2 *object, f32 *center, f32 *degrees) {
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

void ChrObjScaleByMiniGameDraw(FieldObj2 *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ChrObjScaleByXYZMiniGameDraw(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetMotionMiniGameDraw(FieldObj2 *object, s16 motion, f32 frame) {
    object->motion = motion;
    object->frame = frame;
}

void ChrObjSetMotionNumberMiniGameDraw(FieldObj2 *object, s16 motion) {
    object->motion = motion;
}

f32 ChrObjGetMotionFrameMiniGameDraw(FieldObj2 *object) {
    return object->frame;
}

void ChrObjSetMotionFrameMiniGameDraw(FieldObj2 *object, f32 frame) {
    object->frame = frame;
}

/* holds the motion on its last frame */
void ChrObjMotionHoldEndMiniGameDraw(FieldObj2 *object) {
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

f32 ChrObjMotionLastFrameMiniGameDraw(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ChrObjSetFlagsMiniGameDraw(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->flags |= flags;
    } else {
        object->flags &= ~flags;
    }
}

void ChrObjSetFlags2MiniGameDraw(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->motion |= flags;
    } else {
        object->motion &= ~flags;
    }
}

void LightSetColorMiniGameDraw(S22F980_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk28 = fparg0;
    arg0->unk2C = fparg1;
    arg0->unk30 = fparg2;
}

void func_0022F990(void) {
}

void LightSetDirectionMiniGameDraw(S22F998_arg0 *arg0, void *arg1) {
    u8 *new_var2; /* matching quirk */
    int temp_new;
    new_var2 = (u8 *) arg1;
    arg0->unk10 = (f32) (*((f32 *) (new_var2 + 0)));
    temp_new = new_var2 + 4;
    new_var2 = (u8 *) (arg1 + 4);
  do { arg0->unk14 = (f32) (*((f32 *) temp_new)); } while (0); /* matching quirk */
    *((f32 *) (((u8 *) (*(&arg0))) + 0x18)) = (f32) (*((f32 *) (new_var2 + 4)));
}

unsigned long long LightGetDirectionMiniGameDraw(S22F9B8_arg0 *arg0, S22F9B8_arg1 *arg1) {
    arg1->unk0 = (f32) (arg0->unk10);
    arg1 = ((u8 *) arg1) + 0x4;
    *((f32 *) arg1) = (f32) (arg0->unk14);
    *((f32 *) (((u8 *) ((u8 *) arg1 + 0x2)) + 0x2)) = (f32) (arg0->unk18);
}

void LightSetDirectionXYZMiniGameDraw(S22F9D8_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk10 = fparg0;
    arg0->unk14 = fparg1;
    arg0->unk18 = fparg2;
}

void LightGetDirectionXYZMiniGameDraw(S22F9E8_arg0 *arg0, f32 *arg1) {
    *arg1 = arg0->unk10;
    *arg1 = arg0->unk14;
    *arg1 = arg0->unk18;
}

void LightSetIntensityMiniGameDraw(S22FA08_arg0 *arg0, f32 fparg0, f32 fparg1) {
    arg0->unk3C = fparg0;
    arg0->unk40 = fparg1;
}

void LightGetIntensityMiniGameDraw(S22FA18_arg0 *arg0, f32 *arg1, f32 *arg2) {
    *arg1 = arg0->unk3C;
    *arg2 = arg0->unk40;
}

void LightSetSpotAnglesMiniGameDraw(S22FA30_arg0 *arg0, f32 fparg0, f32 fparg1) {
    arg0->unk34 = fparg0;
    arg0->unk38 = fparg1;
}

void LightSetRangeMiniGameDraw(S22FA40_arg0 *arg0, f32 fparg0, f32 fparg1) {
    arg0->unk1C = fparg0;
    arg0->unk20 = fparg1;
}

void LightSetPositionMiniGameDraw(S22FA50_arg0 *arg0, void *arg1) {
    u8 *new_var2; /* matching quirk */
    int temp_new;
    new_var2 = (u8 *) arg1;
    arg0->unk4 = (f32) (*((f32 *) (new_var2 + 0)));
    temp_new = new_var2 + 4;
    new_var2 = (u8 *) (arg1 + 4);
  do { arg0->unk8 = (f32) (*((f32 *) temp_new)); } while (0); /* matching quirk */
    *((f32 *) (((u8 *) (*(&arg0))) + 0xC)) = (f32) (*((f32 *) (new_var2 + 4)));
}

void LightGetPositionMiniGameDraw(S22FA70_arg0 *arg0, S22FA70_arg1 *arg1) {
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

void LightSetPositionXYZMiniGameDraw(S22FA90_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk4 = fparg0;
    arg0->unk8 = fparg1;
    arg0->unkC = fparg2;
}

void LightGetPositionXYZMiniGameDraw(S22FAA0_arg0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = arg0->unk4;
    *arg2 = arg0->unk8;
    *arg3 = arg0->unkC;
}

void LightOnMiniGameDraw(S22FAC0_arg0 *arg0) {
    arg0->unk3 = (u8) (arg0->unk3 | 1);
}

void LightOffMiniGameDraw(S22FAC0_arg0 *arg0) {
    arg0->unk3 = (u8) (arg0->unk3 & 0xFE);
}

void LaneGameStart(void) {
    if (gLaneGameState == 0) {
        gLaneGameState = 1;
        gLaneGameLevel = ScriptVarRead(0, 0x13) & 7;
    }
}

/* runs the mini game, and says how it ended */
s32 LaneGameUpdate(void) {
    Vec unused;

    switch (gLaneGameState) {
    case 0:
        return;
    case 1:
        gLaneGameState = 2;
        break;
    case 2:
        FldMoveCmdGlobalAdd11(0, 0);
        gLaneGameTimer = 0;
        gLaneGameState = 3;
        break;
    case 3:
        if (gLaneGameTimer == 0) {
            gLaneGameState = 4;
        }
        break;
    case 4:
        LaneGameSetup();
        CamLockSet(0, 1);
        CamLockSet(1, 1);
        gCamTiltEnabled = 0;
        camField.lookAt[0] = 4500.0f;
        camField.lookAt[1] = 80.0f;
        camField.lookAt[2] = 640.0f;
        camField.pitch = 0xB60;
        camField.yaw = 0x4000;
        camField.zoom = 0.88f;
        if (gLaneGameLevel == 0) {
            gLaneGameState = 50;
        } else {
            gLaneGameState = 5;
        }
        break;
    case 5:
        FldMoveCmdGlobalAdd12(30, 0.0f);
        gLaneGameTimer = 45;
        gLaneGameState = 6;
        break;
    case 7:
        LaneGameQuadDraw(gLaneGameStartQuad);
        if (gLaneGameTimer == 0) {
            gLaneGameState = 10;
        }
        break;
    case 10:
        LaneGameTargetsUpdate();
        LaneGameHazardUpdate();
        LaneGamePlayerUpdate();
        LaneGameRunnerAct();
        func_00231188();
        if (gLaneGameSecondFrames > 0) {
            gLaneGameSecondFrames--;
            if (gLaneGameSecondFrames == 0) {
                gLaneGameSecondFrames = 30;
                gLaneGameSecondsLeft--;
            }
        }
        if (gLaneGameSecondsLeft == 0) {
            SndPlay(SndAlloc(0xDBA), 0xDBA);
            gLaneGameTimer = 150;
            gLaneGameState = 20;
        }
        if (gLaneGameSecondsLeft < 4 && gLaneGameSecondFrames == 30) {
            SndPlay(SndAlloc(0xDB9), 0xDB9);
        }
        break;
    case 20:
        LaneGameQuadDraw(gLaneGameFinishQuad);
        ChrObjSetFlagsMiniGameDraw(gLaneGameRunner->body, 0x1000, 0);
        if (gLaneGameTimer == 0 || gFieldPad->pressed & 2) {
            FldMoveCmdGlobalAdd12(30, 1.0f);
            gLaneGameTimer = 30;
            gLaneGameState = 21;
        }
        break;
    case 21:
        if (gLaneGameTimer == 0) {
            gLaneGameState = 22;
        }
        break;
    case 22:
        gLaneGameRunner->flags &= ~0x40;
        ChrObjSetFlagsMiniGameDraw(gLaneGameRunner->body, 0x1000, 1);
        ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->body, 0);
        gLaneGameRunner->body->pos.x = gLaneGameSavedPosition.x;
        gLaneGameRunner->body->pos.y = gLaneGameSavedPosition.y;
        gLaneGameRunner->body->pos.z = gLaneGameSavedPosition.z;
        gLaneGameRunner->yaw = gLaneGameSavedAngle;
        gLaneGameState = 23;
        break;
    case 23:
        gLaneGameState = 24;
        break;
    case 24:
        gLaneGameState = 0;
        CamLockSet(0, 0);
        CamLockSet(1, 0);
        camField.pitch = 0x16C1;
        gCamTiltEnabled = 1;
        camField.zoom = 1.0f;
        if (gLaneGameScore >= gLaneGameGoalByLevel[gLaneGameLevel]) {
            ScriptVarWrite(0, 0x12, 2);
            gLaneGameResult = 1;
        } else {
            ScriptVarWrite(0, 0x12, 1);
            gLaneGameResult = 0;
        }
        break;
    case 50:
        gLaneGameTargets[0].x = -150.0f;
        gLaneGameTargets[1].x = -50.0f;
        gLaneGameTargets[2].x = -250.0f;
        gLaneGameTargetModels[0]->z = gLaneGameTargets[0].x + -1050.0f;
        gLaneGameTargetModels[1]->z = gLaneGameTargets[1].x + -1050.0f;
        gLaneGameTargetModels[2]->z = gLaneGameTargets[2].x + -1050.0f;
        FldMoveCmdGlobalAdd12(30, 0.0f);
        gLaneGameTimer = 75;
        gLaneGameState = 51;
        break;
    case 51:
        if (gLaneGameTimer == 0) {
            ScriptVarWrite(0, 0x13C, 1);
            gLaneGameState = 52;
        }
        break;
    case 52:
        if (ScriptVarRead(0, 0x13C) == 2) {
            ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->body, 3);
            gLaneGameRunner->yaw = -0x4000;
            gLaneGameState = 53;
        }
        break;
    case 53:
        gLaneGameRunner->body->pos.x += 53.4f;
        if (gLaneGameRunner->body->pos.x >= 4360.0f) {
            LaneGameTryCatch();
            gLaneGameRunner->yaw = 0x4000;
            gLaneGameState = 54;
        }
        break;
    case 54:
        gLaneGameRunner->body->pos.x -= 53.4f;
        if (gLaneGameRunner->body->pos.x <= 4200.0f) {
            gLaneGameRunner->body->pos.x = 4200.0f;
            ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->body, 1);
            gLaneGameRunner->yaw = -0x4000;
            gLaneGameTimer = 30;
            gLaneGameState = 55;
        }
        break;
    case 6:
    case 55:
        if (gLaneGameTimer == 0) {
            SndPlay(SndAlloc(0xDB8), 0xDB8);
            gLaneGameTimer = 30;
            gLaneGameState = 7;
        }
        break;
    }
    if (gLaneGameTimer > 0) {
        gLaneGameTimer--;
    }
    if (gLaneGameState >= 5 && gLaneGameState < 22) {
        LaneGameDrawScore();
    }
    if (gLaneGameState >= 50 && gLaneGameState < 56) {
        LaneGameDrawScore();
    }
    return gLaneGameResult;
}

void LaneGamePlayerUpdate(void) {
    if (gLaneGameRunnerDelay > 0) {
        if (gLaneGameRunnerShake >= 0) {
            gLaneGameRunnerShake = -1;
            gLaneGameRunner->body->pos.z += 2.0f;
        } else {
            gLaneGameRunnerShake = 1;
            gLaneGameRunner->body->pos.z -= 2.0f;
        }
        gLaneGameRunner->yaw = -0x4000;
        ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->body, 1);
        return;
    }
    if (gLaneGameRunnerShake == 0) {
        gLaneGameRunnerZ = gLaneGameRunner->body->pos.z;
    } else {
        gLaneGameRunnerShake = 0;
        gLaneGameRunner->body->pos.z = gLaneGameRunnerZ;
    }
    if (gLaneGameCatchPressTimer > 0) {
        gLaneGameCatchPressTimer--;
    } else if (gFieldPad->pressed & 4) {
        gLaneGameCatchPressTimer = 5;
    }
    switch (gLaneGameRunnerAction) {
    case 0:
        if (gLaneGameCatchPressTimer > 0) {
            gLaneGameRunnerAction = 7;
        } else if (gFieldPad->held & 0x80) {
            gLaneGameRunnerAction = 3;
        }
        break;
    case 1:
        if (gLaneGameCatchPressTimer > 0) {
            gLaneGameRunnerAction = 8;
        } else if (gFieldPad->held & 0x80) {
            gLaneGameRunnerAction = 4;
        } else if (gFieldPad->held & 0x40) {
            gLaneGameRunnerAction = 6;
        }
        break;
    case 2:
        if (gLaneGameCatchPressTimer > 0) {
            gLaneGameRunnerAction = 9;
        } else if (gFieldPad->held & 0x40) {
            gLaneGameRunnerAction = 5;
        }
        break;
    case 3:
        if (gLaneGameRunner->body->pos.z <= 650.0f) {
            if (gFieldPad->held & 0x80) {
                gLaneGameRunnerAction = 4;
            } else {
                gLaneGameRunnerAction = 1;
            }
        } else if (gFieldPad->held & 0x40) {
            gLaneGameRunnerAction = 6;
        }
        break;
    case 4:
        if (gLaneGameRunner->body->pos.z <= 300.0f) {
            gLaneGameRunnerAction = 2;
        } else if (gFieldPad->held & 0x40) {
            gLaneGameRunnerAction = 5;
        }
        break;
    case 5:
        if (gLaneGameRunner->body->pos.z >= 650.0f) {
            if (gFieldPad->held & 0x40) {
                gLaneGameRunnerAction = 6;
            } else {
                gLaneGameRunnerAction = 1;
            }
        } else if (gFieldPad->held & 0x80) {
            gLaneGameRunnerAction = 4;
        }
        break;
    case 6:
        if (gLaneGameRunner->body->pos.z >= 1000.0f) {
            gLaneGameRunnerAction = 0;
        } else if (gFieldPad->held & 0x80) {
            gLaneGameRunnerAction = 3;
        }
        break;
    case 7:
        if (gLaneGameRunner->body->pos.x >= 4360.0f) {
            if (LaneGameTryCatch()) {
                gLaneGameRunnerAction = 13;
            } else {
                gLaneGameCatchPause = 10;
                gLaneGameRunnerAction = 10;
            }
        }
        break;
    case 8:
        if (gLaneGameRunner->body->pos.x >= 4360.0f) {
            if (LaneGameTryCatch()) {
                gLaneGameRunnerAction = 14;
            } else {
                gLaneGameCatchPause = 10;
                gLaneGameRunnerAction = 11;
            }
        }
        break;
    case 9:
        if (gLaneGameRunner->body->pos.x >= 4360.0f) {
            if (LaneGameTryCatch()) {
                gLaneGameRunnerAction = 15;
            } else {
                gLaneGameCatchPause = 10;
                gLaneGameRunnerAction = 12;
            }
        }
        break;
    case 10:
        if (gLaneGameCatchPause > 0) {
            gLaneGameCatchPause--;
        } else {
            gLaneGameRunnerAction = 13;
        }
        break;
    case 11:
        if (gLaneGameCatchPause > 0) {
            gLaneGameCatchPause--;
        } else {
            gLaneGameRunnerAction = 14;
        }
        break;
    case 12:
        if (gLaneGameCatchPause > 0) {
            gLaneGameCatchPause--;
        } else {
            gLaneGameRunnerAction = 15;
        }
        break;
    case 13:
        if (gLaneGameRunner->body->pos.x <= 4200.0f) {
            if (gFieldPad->held & 0x80) {
                gLaneGameRunnerAction = 3;
            } else {
                gLaneGameRunnerAction = 0;
            }
        }
        break;
    case 14:
        if (gLaneGameRunner->body->pos.x <= 4200.0f) {
            if (gFieldPad->held & 0x80) {
                gLaneGameRunnerAction = 4;
            } else if (gFieldPad->held & 0x40) {
                gLaneGameRunnerAction = 6;
            } else {
                gLaneGameRunnerAction = 1;
            }
        }
        break;
    case 15:
        if (gLaneGameRunner->body->pos.x <= 4200.0f) {
            if (gFieldPad->held & 0x80) {
                gLaneGameRunnerAction = 5;
            } else {
                gLaneGameRunnerAction = 2;
            }
        }
        break;
    }
}

void LaneGameRunnerAct(void) {
    MiniBody *model;
    s32 count;

    if (gLaneGameRunnerDelay > 0) {
        return;
    }
    switch (gLaneGameRunnerAction) {
    case 0:
        model = gLaneGameRunner->body;
        gLaneGameRunner->yaw = -0x4000;
        model->pos.x = 4200.0f;
        model->pos.z = 1000.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 1);
        gLaneGameLane = 0;
        break;
    case 1:
        model = gLaneGameRunner->body;
        gLaneGameRunner->yaw = -0x4000;
        model->pos.x = 4200.0f;
        model->pos.z = 650.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 1);
        gLaneGameLane = 1;
        break;
    case 2:
        model = gLaneGameRunner->body;
        gLaneGameRunner->yaw = -0x4000;
        model->pos.x = 4200.0f;
        model->pos.z = 300.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 1);
        gLaneGameLane = 2;
        break;
    case 3:
        model = gLaneGameRunner->body;
        gLaneGameRunner->yaw = 0;
        model->pos.x = 4200.0f;
        model->pos.z -= 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case 4:
        model = gLaneGameRunner->body;
        gLaneGameRunner->yaw = 0;
        model->pos.x = 4200.0f;
        model->pos.z -= 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case 5:
        model = gLaneGameRunner->body;
        gLaneGameRunner->yaw = 0x8000;
        model->pos.x = 4200.0f;
        model->pos.z += 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case 6:
        model = gLaneGameRunner->body;
        gLaneGameRunner->yaw = 0x8000;
        model->pos.x = 4200.0f;
        model->pos.z += 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case 7:
    case 8:
    case 9:
        model = gLaneGameRunner->body;
        gLaneGameRunner->yaw = -0x4000;
        model->pos.x += 53.4f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameStepCount++;
        break;
    case 10:
    case 11:
    case 12:
        gLaneGameRunner->yaw = -0x4000;
        gLaneGameRunner->body->pos.x = 4360.0f;
        ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->body, 1);
        break;
    case 13:
    case 14:
    case 15:
        model = gLaneGameRunner->body;
        gLaneGameRunner->yaw = 0x4000;
        model->pos.x -= 53.4f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameStepCount++;
        break;
    }
    if (gLaneGameStepCount >= 11) {
        gLaneGameStepCount = 0;
        SndPlay(SndAlloc(0xDB6), 0xDB6);
    }
}

void LaneGameTargetsUpdate(void) {
    f32 v[3];
    void *p;
    s32 i;
    s32 rank;

    if (gLaneGameLevel < 3) {
        rank = 0;
    } else if (gLaneGameLevel < 6) {
        rank = 1;
    } else {
        rank = 2;
    }
    for (i = 0; i < 3; i++) {
        if (gLaneGameTargets[i].x < gLaneGameTargets[i].target) {
            gLaneGameTargets[i].x += gLaneGameTargets[i].speed;
            if (gLaneGameTargets[i].x > gLaneGameTargets[i].target) {
                gLaneGameTargets[i].x = gLaneGameTargets[i].target;
            }
        } else if (gLaneGameTargets[i].x > gLaneGameTargets[i].target) {
            gLaneGameTargets[i].x -= gLaneGameTargets[i].speed;
            if (gLaneGameTargets[i].x < gLaneGameTargets[i].target) {
                gLaneGameTargets[i].x = gLaneGameTargets[i].target;
            }
        } else if (gLaneGameTargets[i].wait > 0) {
            gLaneGameTargets[i].wait--;
        } else if (gLaneGameTargets[i].x == -700.0f) {
            gLaneGameTargets[i].flags |= 1;
            gLaneGameItemModels[i]->flags &= ~8U;
            gLaneGameTargets[i].target = 0.0f - RandSpreadMiniGameDraw(120.0f);
            gLaneGameTargets[i].speed =
                gLaneGameTargetSpeeds[gLaneGameLevel].back + RandScaleMiniGameDraw(gLaneGameTargetSpeeds[gLaneGameLevel].backRange);
            gLaneGameTargets[i].wait = gLaneGameTargetWaits[rank].back + RandScaleMiniGameDraw(gLaneGameTargetWaits[rank].backRange);
        } else if (gLaneGameTargets[i].flags & 1) {
            gLaneGameTargets[i].target = 0.0f - RandSpreadMiniGameDraw(120.0f);
            gLaneGameTargets[i].speed = gLaneGameTargetSpeeds[gLaneGameLevel].out + RandScaleMiniGameDraw(gLaneGameTargetSpeeds[gLaneGameLevel].outRange);
            gLaneGameTargets[i].wait = gLaneGameTargetWaits[rank].out + RandScaleMiniGameDraw(gLaneGameTargetWaits[rank].outRange);
        } else {
            gLaneGameTargets[i].target = -700.0f;
            gLaneGameTargets[i].speed =
                gLaneGameTargetSpeeds[gLaneGameLevel].back + RandScaleMiniGameDraw(gLaneGameTargetSpeeds[gLaneGameLevel].backRange);
            gLaneGameTargets[i].wait = gLaneGameTargetWaits[rank].back + RandScaleMiniGameDraw(gLaneGameTargetWaits[rank].backRange);
        }
        gLaneGameTargetModels[i]->z = gLaneGameTargets[i].x + -1050.0f;
    }
    for (i = 0; i < 3 && (p = FldPointLightFindById(i + 4)) != NULL; i++) {
        v[0] = 4500.0f;
        v[1] = gLaneGameTargets[i].x + 130.0f;
        v[2] = 1000.0f - i * 350.0f;
        LightSetPositionMiniGameDraw(p, v);
        if (gLaneGameTargets[i].flags & 1) {
            LightOnMiniGameDraw(p);
        } else {
            LightOffMiniGameDraw(p);
        }
    }
}

void LaneGameHazardUpdate(void) {
    LaneModel *obj;
    f32 *p;
    f32 range;
    f32 dx;
    f32 dy;
    f32 dz;
    if (gLaneGameLevel == 0) {
        return;
    }
    switch (gLaneGameHazardState) {
    case 0:
        if (gLaneGameHazardDelay > 0) {
            gLaneGameHazardDelay--;
            break;
        }
        range = RandScaleMiniGameDraw(3.0f);
        gLaneGameHazard->y = 300.0f;
        gLaneGameHazard->x = 4360.0f;
        if (range < 1.0f) {
            gLaneGameHazard->z = 1000.0f;
        } else if (range < 2.0f) {
            gLaneGameHazard->z = 650.0f;
        } else {
            gLaneGameHazard->z = 300.0f;
        }
        gLaneGameHazardVelocity[0] = 0.0f;
        gLaneGameHazardState = 1;
        gLaneGameHazardVelocity[1] = -28.0f;
        gLaneGameHazard->flags &= ~8;
        gLaneGameHazardVelocity[2] = 0.0f;
        break;
    case 1:
        gLaneGameHazardVelocity[1] += -4.0f;
        obj = gLaneGameHazard;
        p = (f32 *) gLaneGameRunner->body;
        obj->x += gLaneGameHazardVelocity[0];
        obj->y += gLaneGameHazardVelocity[1];
        obj->z += gLaneGameHazardVelocity[2];
        dz = obj->z - p[4];
        dx = obj->x - p[2];
        dy = obj->y - p[3];
        if ((njSqrt((dx * dx) + (dz * dz)) < 20.0f) && (__builtin_fabsf(dy) < 40.0f)) {
            gLaneGameRunnerDelay = 150;
            gLaneGameHazardState = 2;
            SndPlay(SndAlloc(0xDB7), 0xDB7);
        }
        if (gLaneGameHazard->y < (-100.0f)) {
            gLaneGameHazardState = 3;
        }
        break;
    case 2:
        if (gLaneGameRunnerDelay > 0) {
            gLaneGameRunnerDelay--;
            gLaneGameHazard->x = gLaneGameRunner->body->pos.x;
            gLaneGameHazard->y = gLaneGameRunner->body->pos.y;
            gLaneGameHazard->z = gLaneGameRunner->body->pos.z;
            break;
        }
        gLaneGameHazardVelocity[0] = RandScaleMiniGameDraw(15.0f);
        gLaneGameHazardVelocity[1] = 0.0f;
        gLaneGameHazardVelocity[2] = RandSpreadMiniGameDraw(15.0f);
        gLaneGameHazardState = 3;
        break;
    case 3:
        gLaneGameHazardVelocity[1] += -4.0f;

        gLaneGameHazard->x += gLaneGameHazardVelocity[0];
        gLaneGameHazard->y += gLaneGameHazardVelocity[1];
        gLaneGameHazard->z += gLaneGameHazardVelocity[2];
        if (gLaneGameHazard->y < (-500.0f)) {
            gLaneGameHazard->flags |= 8;
            gLaneGameHazardState = 0;
            gLaneGameHazardDelay = gLaneGameDropWaits[gLaneGameLevel] + RandScaleMiniGameDraw(30.0f);
        }
        break;
    }
}

void func_00231188(void) {
}

void LaneGameDrawScore(void) {
    LaneGameQuadDraw(&gLaneGameQuads);
    DbgDrawTwoDigits(0x34, 0x4C, gLaneGameSecondsLeft, 0);
    LaneGameQuadDraw((s32 *) (((u8 *) (&gLaneGameQuads)) + 0x28));
    DbgDrawTwoDigits(0x1D6, 0x17A, gLaneGameScore, 1);
    LaneGameQuadDraw((s32 *) (((u8 *) (&gLaneGameQuads)) + 0xA0));
    DbgDrawTwoDigits(0x224, 0x19A, gLaneGameGoalByLevel[gLaneGameLevel], 2);
}

void LaneGameSetup(void) {
    LaneModel *effect;
    s32 i;

    gLaneGameResult = -1;
    gLaneGameSecondsLeft = 30;
    gLaneGameSecondFrames = 30;
    gLaneGameScore = 0;
    gLaneGameRunner = PartyGetMemberById(1);
    gLaneGameRunner->flags |= 0x40;
    gLaneGameSavedPosition.x = gLaneGameRunner->body->pos.x;
    gLaneGameSavedPosition.y = gLaneGameRunner->body->pos.y;
    gLaneGameSavedPosition.z = gLaneGameRunner->body->pos.z;
    gLaneGameSavedAngle = gLaneGameRunner->yaw;
    gLaneGameRunnerAction = 1;
    gLaneGameLane = 1;
    gLaneGameRunner->body->pos.x = 4200.0f;
    gLaneGameRunner->body->pos.y = 0.0f;
    gLaneGameRunner->body->pos.z = 650.0f;
    gLaneGameRunner->yaw = -0x4000;
    ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->body, 1);
    ChrObjSetMotionFrameMiniGameDraw(gLaneGameRunner->body, 0.0f);
    gLaneGameCatchPressTimer = 0;
    gLaneGameCatchPause = 0;
    gLaneGameRunnerDelay = 0;
    gLaneGameStepCount = 0;
    effect = FldObjFindById(1);
    gLaneGameTargetModels[0] = ChrModelFindPart(effect, 1);
    gLaneGameTargetModels[1] = ChrModelFindPart(effect, 2);
    gLaneGameTargetModels[2] = ChrModelFindPart(effect, 3);
    gLaneGameItemModels[0] = ChrModelFindPart(effect, 4);
    gLaneGameItemModels[1] = ChrModelFindPart(effect, 5);
    gLaneGameItemModels[2] = ChrModelFindPart(effect, 6);
    gLaneGameTargetModels[0]->flags &= ~1U;
    gLaneGameTargetModels[1]->flags &= ~1U;
    gLaneGameTargetModels[2]->flags &= ~1U;
    gLaneGameItemModels[0]->flags &= ~8U;
    gLaneGameItemModels[1]->flags &= ~8U;
    gLaneGameItemModels[2]->flags &= ~8U;
    for (i = 0; i < 3; i++) {
        gLaneGameTargets[i].flags = 1;
        gLaneGameTargets[i].x = gLaneGameTargets[i].target = -700.0f;
        gLaneGameTargets[i].speed = 0;
        gLaneGameTargets[i].wait = 0;
    }
    LaneGameTargetsUpdate();
    gLaneGameHazard = FldObjFindById(2);
    gLaneGameHazard->flags |= 8;
    gLaneGameHazardState = 0;
    gLaneGameHazardDelay = gLaneGameDropWaits[gLaneGameLevel] + RandScaleMiniGameDraw(60.0f);
}

f32 RandSpreadMiniGameDraw(f32 fparg0) {
    return (((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) - 0.5f) * (2.0f * fparg0);
}

f32 RandScaleMiniGameDraw(f32 fparg0) {
    return (f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f * fparg0;
}

s32 LaneGameTryCatch(void) {
    s32 i = gLaneGameLane;
    LaneTarget *e = &gLaneGameTargets[i];
    s32 flags = e->flags;
    s32 result = 0;

    if ((flags & 1) && __builtin_fabsf(e->x - 0.0f) < 70.0f) {
        e->flags = flags & -2;
        result = 1;
        gLaneGameItemModels[i]->flags |= 8;
        gLaneGameScore++;
        SndPlay(SndAlloc(9), 9);
    }
    return result;
}

void LaneGameQuadDraw(QuadDesc *q) {
    QuadVert v[4];
    f32 x = q->x;
    f32 y = q->y;
    f32 y1 = y + q->h;
    f32 x1 = x + q->w;
    f32 z = q->z;
    s32 color = q->color;
    f32 u0 = q->u0;
    f32 v0 = q->v0;
    f32 v1 = q->v1;
    f32 u1 = q->u1;
    v[0].x = x;
    v[0].y = y;
    v[0].z = z;
    v[0].u = u0;
    v[0].v = v0;
    v[0].color = color;
    v[1].x = x;
    v[1].y = y1;
    v[1].z = z;
    v[1].u = u0;
    v[1].v = v1;
    v[1].color = color;
    v[2].x = x + q->w;
    v[2].y = y;
    v[2].z = z;
    v[2].u = u1;
    v[2].v = v0;
    v[2].color = color;
    v[3].x = x + q->w;
    v[3].y = y1;
    v[3].z = z;
    v[3].u = u1;
    v[3].v = v1;
    v[3].color = color;
    njDrawTexture(v, 4, 0x64, 1);
}

void DbgDrawTwoDigits(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 ones = arg2 % 10;

    DbgDrawDigit(arg0, arg1, arg2 / 10, arg3);
    DbgDrawDigit(arg0 + 0x1F, arg1, ones, arg3);
}

void DbgDrawDigit(s32 x, s32 y, s32 digit, s32 mode) {
    S231788Vertex quad[4];
    s32 size;
    if (digit < 8) {
        quad[0].t = 0.0f;
        quad[3].t = 0.125f;
    } else {
        quad[0].t = 0.25f;
        quad[3].t = 0.375f;
    }
    if (digit >= 8) {
        digit -= 8;
    }
    quad[0].s = digit * 0.125;
    quad[3].s = (digit * 0.125) + 0.125;
    switch (mode) {
        case 0:
            size = 0x20;
            break;
        case 1:
            size = 0x40;
            y += 4;
            quad[0].t = quad[0].t + 0.5;
            quad[3].t = quad[3].t + 0.625;
            break;
        case 2:
            size = 0x20;
            quad[0].t = quad[0].t + 0.5;
            quad[3].t = quad[3].t + 0.625;
            break;
    }
    quad[0].x = x;
    quad[0].y = y;
    quad[0].z = 0.5f;
    quad[0].colour = 0xFFFFFFFF;
    quad[1].x = x;
    quad[1].y = y + size;
    quad[1].z = 0.5f;
    quad[1].s = quad[0].s;
    quad[1].t = quad[3].t;
    quad[1].colour = 0xFFFFFFFF;
    quad[2].x = x + 27;
    quad[2].y = y;
    quad[2].z = 0.5f;
    quad[2].s = quad[3].s;
    quad[2].t = quad[0].t;
    quad[2].colour = 0xFFFFFFFF;
    quad[3].x = x + 27;
    quad[3].y = y + size;
    quad[3].z = 0.5f;
    quad[3].colour = 0xFFFFFFFF;
    ((void (*)(S231788Vertex *, s32, s32, s32)) (*((s32 *) 0x10061C)))(quad, 4, 0x64, 1);
}

void LaneGameDrawSquare(f32 x, f32 y, f32 z) {
    S231998 v[4];
    v[0].color = -1;
    v[1].color = -1;
    v[2].color = -1;
    v[3].color = -1;
    v[0].x = x;
    v[0].y = y + 25.0f;
    v[0].z = z + 25.0f;
    v[1].x = x;
    v[1].y = y - 25.0f;
    v[1].z = z + 25.0f;
    v[2].x = x;
    v[2].y = y + 25.0f;
    v[2].z = z - 25.0f;
    v[3].x = x;
    v[3].y = y - 25.0f;
    v[3].z = z - 25.0f;
    ((void (*)(S231998 *, s32, s32)) (*((s32 *) 0x1005F0)))(v, 4, 0);
}
