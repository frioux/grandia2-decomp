/*
 * A mini game in which the player and a rival pull against each other, with
 * its gauges and sounds.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "field_gph.h"
#include "field_pad.h"
#include "field_camera.h"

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
} S22AF98_arg0;

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} MiniModel;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 angle;
    MiniModel *model;
} MiniActor;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    MiniModel *model;
    u8 pad10[0x14];
    s32 angle;
} MiniObject;

typedef struct {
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

typedef struct {
    u8 pad0[0x18];
    u16 unk18;
} S22C9F0Info;

typedef struct {
    f32 stamina;
    f32 power;
    f32 drain;
    f32 grip;
    s32 bonus;
    f32 goal;
} Puller;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
    f32 u;
    f32 v;
} TexVertex;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} GaugeVertex;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    s32 color;
} QuadVert;

/* how far the arms lean: positive towards the player's win */
typedef struct {
    f32 lean;
} MiniGameArm;

extern Motion *ChrModelGetMotion(void *, s16);
extern s32 ScriptVarRead(s32, s32);
extern s16 gMiniGameState;
extern s16 gMiniGameLevel;
extern s16 gMiniGameSoundCount;
extern s32 gMiniGameSound;
extern QuadDesc gMiniGameQuads[];
extern s16 gMiniGameResult;
extern f32 gMiniGameSavedPositions[2][3];
extern s32 gMiniGameSavedAngles[2];
extern s16 gMiniGameRound;
extern s16 gMiniGameWins[2];
extern MiniGameArm gMiniGameArm;
extern s16 gMiniGameClockMinutes;
extern s16 gMiniGameClockSeconds;
extern s16 gMiniGameClockFrames;
extern s16 gMiniGameStartTiming;
extern s16 gMiniGameTimer;
extern s16 gFieldBarSlideFrame;
extern s16 gMiniGameGoTimer;
extern s16 gMiniGameScriptedDelay;
extern MiniActor *gMiniGamePlayerActor;
extern MiniObject *gMiniGameRivalActor;
extern s32 GphWipeStart(s32, s32, s32);
extern void ScriptVarWrite(s32, s32, s32);
extern s32 SndAlloc(s32);
extern void SndFree(s32);
extern s32 SndPlay(s32, s32);
extern MiniActor *PartyMemberGet(s32);
extern MiniActor *PartyGetMemberById(s32);
extern Puller *gMiniGamePlayer;
extern s16 gMiniGameBoostTimer;
extern Puller *gMiniGameRival;
extern f32 gMiniGameRivalFinishValues[];
extern f32 gMiniGameRivalPhaseValues[][4];
extern s16 gMiniGameRivalPhaseTimer;
extern s16 gMiniGameRivalPhase;
extern f32 gMiniGameRecoveryByLevel[];
extern f32 gMiniGameArmBoost;
extern Puller gMiniGamePullers[2];
extern f32 gMiniGameGaugeFrameTops[];
extern TexVertex gMiniGameGaugeFrameVerts[];
extern GaugeVertex gFieldBarSlideVerts[];
extern s32 __fixunssfsi(f32);
extern s16 gMiniGameSoundDelay;
extern s16 gMiniGameFallSoundDone;
extern s16 gMiniGameEmptySoundDone;
extern s16 gMiniGameSoundTimer;
extern MiniActor *gMiniGameBystander;
extern f32 gMiniGamePlayerDrainByLevel[];
extern f32 gMiniGameRivalDrainByLevel[];
extern void FieldMapKeptTablesLoad(s32);
extern MiniObject *ChrTenantFindById(s32);

void MiniGamePlayerUpdate(void);
void MiniGameRivalUpdate(void);
void MiniGamePullUpdate(void);
void MiniGameDrawMarks(void);
void MiniGameGaugesDraw(void);
void FieldBarSlideDraw(void);
void MiniGameRoundReset(void);
void MiniGameSetup(void);
f32 RandSpreadMiniGame(f32 fparg0);
void MiniGameQuadDraw(QuadDesc *q);
void MiniGameSetScales(void);
void MiniGameSoundUpdate(void);

s32 MiniGameTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirMiniGame(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirMiniGame(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirMiniGame(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirMiniGame(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirMiniGame(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirMiniGame(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointMiniGame(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointMiniGame(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWMiniGame(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleMiniGame(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidMiniGame(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddMiniGame(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubMiniGame(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulMiniGame(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3MiniGame(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyMiniGame(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterMiniGame(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeMiniGame(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossMiniGame(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotMiniGame(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisMiniGame(f32 *in, f32 *out) {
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

void ObjMoveToMiniGame(Mover *m, f32 *pos) {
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

void ObjMoveToXYZMiniGame(S22AF98_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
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
void ObjSetRotationMiniGame(FieldObj *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjSetRotationXYZMiniGame(FieldObj *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleMiniGame(FieldObj *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleMiniGame(FieldObj *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZMiniGame(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionMiniGame(FieldObj *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZMiniGame(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationMiniGame(FieldObj *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetRotationXYZMiniGame(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleMiniGame(FieldObj *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleMiniGame(FieldObj *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZMiniGame(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateMiniGame(FieldObj *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZMiniGame(FieldObj *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitMiniGame(FieldObj *object, f32 *center, f32 *degrees) {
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

void ObjScaleByMiniGame(FieldObj *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZMiniGame(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetAlphaMiniGame(FieldObj2 *object, s8 alpha) {
    object->alpha = alpha;
}

void ChrObjGetAlphaMiniGame(FieldObj2 *object, s32 *alpha) {
    *alpha = object->alpha;
}

void ChrObjSetPositionMiniGame(FieldObj2 *object, f32 *pos) {
    object->pos[0] = pos[0];
    object->pos[1] = pos[1];
    object->pos[2] = pos[2];
}

void ChrObjSetPositionXYZMiniGame(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ChrObjSetRotationMiniGame(FieldObj2 *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ChrObjSetRotationXYZMiniGame(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ChrObjSetAngleMiniGame(FieldObj2 *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ChrObjSetScaleMiniGame(FieldObj2 *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ChrObjSetScaleXYZMiniGame(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ChrObjGetPositionMiniGame(FieldObj2 *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ChrObjGetPositionXYZMiniGame(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ChrObjGetRotationMiniGame(FieldObj2 *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetRotationXYZMiniGame(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetAngleMiniGame(FieldObj2 *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ChrObjGetScaleMiniGame(FieldObj2 *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ChrObjGetScaleXYZMiniGame(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ChrObjTranslateMiniGame(FieldObj2 *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ChrObjTranslateXYZMiniGame(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ChrObjOrbitMiniGame(FieldObj2 *object, f32 *center, f32 *degrees) {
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

void ChrObjScaleByMiniGame(FieldObj2 *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ChrObjScaleByXYZMiniGame(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetMotionMiniGame(FieldObj2 *object, s16 motion, f32 frame) {
    object->motion = motion;
    object->frame = frame;
}

void ChrObjSetMotionNumberMiniGame(FieldObj2 *object, s16 motion) {
    object->motion = motion;
}

f32 ChrObjGetMotionFrameMiniGame(FieldObj2 *object) {
    return object->frame;
}

void ChrObjSetMotionFrameMiniGame(FieldObj2 *object, f32 frame) {
    object->frame = frame;
}

/* holds the motion on its last frame */
void ChrObjMotionHoldEndMiniGame(FieldObj2 *object) {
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

f32 ChrObjMotionLastFrameMiniGame(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ChrObjSetFlagsMiniGame(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->flags |= flags;
    } else {
        object->flags &= ~flags;
    }
}

void ChrObjSetFlags2MiniGame(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->motion |= flags;
    } else {
        object->motion &= ~flags;
    }
}

void MiniGameStart(void) {
    if (gMiniGameState == 0) {
        gMiniGameState = 1;
        gMiniGameLevel = ScriptVarRead(0, 0x13) & 7;
    }
}

/* runs the arm wrestling, and says who won */
s32 MiniGameUpdate(void) {
    MiniActor *member;
    f32 u;
    s32 i;
    s32 mask;

    switch (gMiniGameState) {
    case 0:
        return;
    case 1:
        gMiniGameState = 2;
        break;
    case 2:
        gMiniGameTimer = 0;
        gMiniGameState = 3;
        break;
    case 3:
        if (gMiniGameTimer == 0) {
            gMiniGameState = 5;
        }
        break;
    case 5:
        MiniGameSetup();
        CamLockSet(0, 1);
        CamLockSet(1, 1);
        camField.lookAt[0] = 0.0f;
        camField.lookAt[1] = 100.0f;
        camField.lookAt[2] = 0.0f;
        camField.pitch = 0x71C;
        camField.yaw = 0x4000;
        camField.zoom = 1.55f;
        gMiniGameState = 10;
    case 10:
        MiniGameRoundReset();
        gMiniGameState = 11;
    case 11:
        GphWipeStart(2, 0, 1);
        gMiniGameTimer = 30;
        gMiniGameState = 12;
        break;
    case 12:
        if (gMiniGameTimer == 0) {
            if (gMiniGameLevel == 0) {
                ScriptVarWrite(0, 0x13C, 1);
                gMiniGameState = 50;
            } else {
                gMiniGameState = 13;
            }
        }
        break;
    case 13:
        gMiniGameTimer = 60;
        gMiniGameState = 14;
    case 14:
        u = gMiniGameRound * 0.125;
        gMiniGameQuads[6].u0 = u + 0.5;
        gMiniGameQuads[6].u1 = u + 0.625;
        MiniGameQuadDraw(&gMiniGameQuads[5]);
        MiniGameQuadDraw(&gMiniGameQuads[6]);
        if (gMiniGameTimer == 0) {
            gMiniGameState = 15;
        }
        break;
    case 15:
        gFieldBarSlideFrame = 30;
        gMiniGameState = 16;
    case 16:
        gMiniGameQuads[8].u0 = 0.0f;
        gMiniGameQuads[8].u1 = 0.5f;
        MiniGameQuadDraw(&gMiniGameQuads[8]);
        FieldBarSlideDraw();
        if (gFieldBarSlideFrame == 0) {
            gMiniGameTimer = 15;
            gMiniGameState = 17;
        }
        if (gFieldPad->held & 0x10000 && gFieldBarSlideFrame < 15) {
            gMiniGameStartTiming = -gFieldBarSlideFrame;
            gMiniGameState = 18;
        }
        break;
    case 17:
        gMiniGameStartTiming = 15 - gMiniGameTimer;
        MiniGameSetScales();
        if (gMiniGameTimer == 0 || gFieldPad->held & 0x10000) {
            gMiniGameState = 18;
        }
        MiniGameRivalUpdate();
        MiniGamePullUpdate();
        break;
    case 18:
        MiniGameSetScales();
        if (gMiniGameStartTiming == 0) {
            SndPlay(SndAlloc(0xDC0), 0xDC0);
        }
        gMiniGameState = 19;
    case 19:
        MiniGamePlayerUpdate();
        MiniGameRivalUpdate();
        MiniGamePullUpdate();
        gMiniGameClockFrames++;
        if (gMiniGameClockFrames == 30) {
            gMiniGameClockFrames = 0;
            gMiniGameClockSeconds++;
        }
        if (gMiniGameClockSeconds == 60) {
            gMiniGameClockSeconds = 0;
            gMiniGameClockMinutes++;
        }
        if (gMiniGameArm.lean >= 300.0f) {
            if (gMiniGameLevel == 0) {
                gMiniGameWins[0] = 2;
            } else {
                gMiniGameWins[0]++;
            }
            gMiniGameState = 20;
        } else if (gMiniGameArm.lean <= -300.0f) {
            gMiniGameWins[1]++;
            gMiniGameState = 20;
        }
        break;
    case 20:
        gMiniGameSoundCount = 5;
        SndFree(gMiniGameSound);
        gMiniGameTimer = 90;
        gMiniGameState = 21;
    case 21:
        if (gMiniGameArm.lean >= 300.0f) {
            gMiniGameQuads[7].u0 = 0.0f;
            gMiniGameQuads[7].u1 = 0.5f;
        } else {
            gMiniGameQuads[7].u0 = 0.5f;
            gMiniGameQuads[7].u1 = 1.0f;
        }
        MiniGameQuadDraw(&gMiniGameQuads[7]);
        if (gMiniGameWins[0] < 2 && gMiniGameWins[1] < 2) {
            if (gMiniGameTimer == 0 || gFieldPad->pressed & 2) {
                gMiniGameRound++;
                GphWipeStart(2, 0, 0);
                gMiniGameTimer = 30;
                gMiniGameState = 22;
            }
        } else if (gMiniGameTimer == 0 || gFieldPad->pressed & 2) {
            gMiniGameState = 30;
        }
        break;
    case 22:
        if (gMiniGameTimer == 0) {
            gMiniGameState = 10;
        }
        break;
    case 30:
        GphWipeStart(2, 0, 0);
        gMiniGameTimer = 30;
        gMiniGameState = 31;
        break;
    case 31:
        if (gMiniGameTimer == 0) {
            gMiniGameState = 32;
        }
        break;
    case 32:
        mask = ~0x40;
        gMiniGamePlayerActor->flags &= mask;
        ChrObjSetMotionNumberMiniGame(gMiniGamePlayerActor->model, 1);
        ChrObjSetFlagsMiniGame(gMiniGamePlayerActor->model, 0x1000, 1);
        gMiniGameRivalActor->flags &= mask;
        ChrObjSetMotionNumberMiniGame(gMiniGameRivalActor->model, 1);
        ChrObjSetFlagsMiniGame(gMiniGameRivalActor->model, 0x1000, 1);
        for (i = 0; i < 3; i++) {
            gMiniGamePlayerActor->model->pos[i] = gMiniGameSavedPositions[0][i];
            gMiniGameRivalActor->model->pos[i] = gMiniGameSavedPositions[1][i];
        }
        gMiniGamePlayerActor->angle = gMiniGameSavedAngles[0];
        gMiniGameRivalActor->angle = gMiniGameSavedAngles[1];
        if (gMiniGameLevel != 0) {
            for (i = 1; i < 4; i++) {
                member = PartyMemberGet(i);
                if (member != NULL) {
                    member->flags |= 1;
                }
            }
        }
        member = PartyGetMemberById(9);
        if (member != NULL) {
            member->flags |= 1;
        }
        SndFree(gMiniGameSound);
        gMiniGameState = 33;
        break;
    case 33:
        gMiniGameState = 34;
        break;
    case 34:
        gMiniGameState = 0;
        CamLockSet(0, 0);
        CamLockSet(1, 0);
        camField.pitch = 0xCCC;
        camField.zoom = 1.0f;
        if (gMiniGameWins[0] > gMiniGameWins[1]) {
            ScriptVarWrite(0, 0x12, 2);
            gMiniGameResult = 1;
        } else {
            ScriptVarWrite(0, 0x12, 1);
            gMiniGameResult = 0;
        }
        break;
    case 50:
        if (ScriptVarRead(0, 0x13C) == 2) {
            gMiniGameScriptedDelay = 600;
            gMiniGameState = 15;
        }
        break;
    }
    if (gMiniGameTimer > 0) {
        gMiniGameTimer--;
    }
    if (gMiniGameGoTimer > 0) {
        gMiniGameGoTimer--;
        gMiniGameQuads[8].u0 = 0.5f;
        gMiniGameQuads[8].u1 = 1.0f;
        MiniGameQuadDraw(&gMiniGameQuads[8]);
    }
    if (gFieldBarSlideFrame > 0) {
        gFieldBarSlideFrame--;
        if (gFieldBarSlideFrame == 0) {
            gMiniGameGoTimer = 30;
            gMiniGameSoundCount = 1;
            SndPlay(gMiniGameSound, 0x6C2);
            SndSetVolume(gMiniGameSound, 0xF5, 0x64);
        }
    }
    if ((gMiniGameState >= 10 && gMiniGameState < 30) || gMiniGameState == 50) {
        MiniGameDrawMarks();
        MiniGameGaugesDraw();
        MiniGameSoundUpdate();
    }
    return gMiniGameResult;
}

void MiniGamePlayerUpdate(void) {
    S22C9F0Info *info = (*(S22C9F0Info *(**)(s32))pdGetPeripheralSlot)(0);

    if ((gFieldPad->pressed & 4) && gMiniGamePlayer->stamina < 65535.0f) {
        gMiniGameBoostTimer = 6;
        gMiniGamePlayer->bonus += 6;
        if (gMiniGamePlayer->bonus > 100) {
            gMiniGamePlayer->bonus = 100;
        }
    }
    if (gMiniGameBoostTimer > 0 || gMiniGamePlayer->stamina <= 0.0f) {
        gMiniGameBoostTimer--;
        gMiniGamePlayer->goal = 0.0f;
    } else {
        gMiniGamePlayer->goal = info->unk18;
    }
}

void MiniGameRivalUpdate(void) {
    f32 v;
    f32 r;

    if (gMiniGameRival->stamina <= 0.0f) {
        v = RandSpreadMiniGame(30.0f);
        gMiniGameRival->goal = gMiniGameRivalFinishValues[gMiniGameLevel] + v;
        return;
    }
    if (gMiniGameRivalPhaseTimer <= 0) {
        gMiniGameRivalPhaseTimer = (s32)RandSpreadMiniGame(60.0f) + 90;
        r = syRand() * (1.0f / 32768.0f);
        if (r < 0.2) {
            gMiniGameRivalPhase = 0;
        } else if (r < 0.5) {
            gMiniGameRivalPhase = 1;
        } else if (r < 0.8) {
            gMiniGameRivalPhase = 2;
        } else {
            gMiniGameRivalPhase = 3;
        }
    }
    gMiniGameRivalPhaseTimer--;
    v = RandSpreadMiniGame(30.0f);
    gMiniGameRival->goal = gMiniGameRivalPhaseValues[gMiniGameLevel][gMiniGameRivalPhase] + v;
}

void MiniGamePullUpdate(void) {
    f32 pull[2];
    f32 value;
    f32 scale;
    s32 i;
    s8 state;

    if (gMiniGamePlayer->bonus > 0) {
        gMiniGamePlayer->bonus--;
        gMiniGamePlayer->stamina += gMiniGameRecoveryByLevel[gMiniGameLevel];
        if (gMiniGamePlayer->stamina > 65535.0f) {
            gMiniGamePlayer->stamina = 65535.0f;
            gMiniGameBoostTimer = 0;
            gMiniGamePlayer->bonus = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (gMiniGamePullers[i].power != gMiniGamePullers[i].goal) {
            value = fabsf(gMiniGamePullers[i].power - gMiniGamePullers[i].goal);
            if (value < 3.0f) {
                value = 1.0f;
            } else if (value < 8.0f) {
                value = 2.0f;
            } else if (value < 16.0f) {
                value = 3.0f;
            } else if (value < 32.0f) {
                value = 5.0f;
            } else if (value < 64.0f) {
                value = 9.0f;
            } else if (value < 96.0f) {
                value = 14.0f;
            } else if (value < 144.0f) {
                value = 20.0f;
            } else if (value < 245.0f) {
                value = 24.0f;
            } else {
                value = 30.0f;
            }
            if (gMiniGamePullers[i].power < gMiniGamePullers[i].goal) {
                gMiniGamePullers[i].power += value;
                if (gMiniGamePullers[i].power > gMiniGamePullers[i].goal) {
                    gMiniGamePullers[i].power = gMiniGamePullers[i].goal;
                }
            } else {
                gMiniGamePullers[i].power -= value;
                if (gMiniGamePullers[i].power < gMiniGamePullers[i].goal) {
                    gMiniGamePullers[i].power = gMiniGamePullers[i].goal;
                }
            }
        }
        value = gMiniGamePullers[i].power;
        if (value >= 255.0f) {
            scale = 4.0f;
        } else if (value > 250.0f) {
            scale = 1.0f;
        } else if (value > 240.0f) {
            scale = 1.3f;
        } else if (value > 220.0f) {
            scale = 1.5f;
        } else if (value > 200.0f) {
            scale = 1.4f;
        } else if (value > 160.0f) {
            scale = 1.3f;
        } else if (value > 120.0f) {
            scale = 1.2f;
        } else if (value > 100.0f) {
            scale = 1.0f;
        } else if (value > 80.0f) {
            scale = 0.9f;
        } else if (value > 60.0f) {
            scale = 0.7f;
        } else if (value > 40.0f) {
            scale = 0.5f;
        } else if (value > 20.0f) {
            scale = 0.3f;
        } else if (value > 0.0f) {
            scale = 0.1f;
        } else {
            scale = 0.0f;
        }
        value = gMiniGamePullers[i].stamina;
        if (value < 3000.0f) {
            scale *= 0.7f;
        } else if (value < 6000.0f) {
            scale *= 0.8f;
        } else if (value < 10000.0f) {
            scale *= 0.9f;
        }
        gMiniGamePullers[i].stamina -= gMiniGamePullers[i].power * gMiniGamePullers[i].drain * scale;
        if (gMiniGamePullers[i].stamina < 0.0f) {
            gMiniGamePullers[i].stamina = 0.0f;
        }
    }
    pull[0] = gMiniGamePlayer->power * gMiniGamePlayer->grip;
    pull[1] = gMiniGameRival->power * gMiniGameRival->grip;
    if (pull[0] != pull[1]) {
        value = fabsf(pull[0] - pull[1]);
        if (value < 40.0f) {
            value = 0.8f;
        } else if (value < 80.0f) {
            value = 0.9f;
        } else if (value < 120.0f) {
            value = 1.0f;
        } else if (value < 160.0f) {
            value = 1.2f;
        } else {
            value = 1.6f;
        }
        value *= gMiniGameArmBoost;
        if (gMiniGameArmBoost > 1.0f) {
            gMiniGameArmBoost -= 0.1f;
            if (gMiniGameArmBoost < 1.0f) {
                gMiniGameArmBoost = 1.0f;
            }
        }
        if (pull[0] > pull[1]) {
            gMiniGameArm.lean += value;
        } else {
            gMiniGameArm.lean -= value;
        }
    }
    if (gMiniGameArm.lean >= 300.0f) {
        gMiniGameArm.lean = 300.0f;
    } else if (gMiniGameArm.lean <= -300.0f) {
        gMiniGameArm.lean = -300.0f;
    }
    if (gMiniGameLevel == 0) {
        state = ScriptVarRead(0, 0x13C);
        if (state == 2) {
            if (gMiniGameScriptedDelay > 0) {
                gMiniGameScriptedDelay--;
            } else {
                gMiniGameArm.lean -= 10.0f;
                if (gMiniGameArm.lean < -250.0f) {
                    ScriptVarWrite(0, 0x13C, 3);
                }
            }
            if (gMiniGameArm.lean >= 250.0f) {
                gMiniGameArm.lean = 250.0f;
            } else if (gMiniGameArm.lean <= -250.0f) {
                gMiniGameArm.lean = -250.0f;
            }
        } else if (state < 6) {
            gMiniGameArm.lean = -250.0f + RandSpreadMiniGame(10.0f);
        } else {
            gMiniGameArm.lean += 10.0f;
        }
    }
    if (gMiniGamePlayer->grip < 1.0f) {
        gMiniGamePlayer->grip += 1.0f / 420.0f;
        if (gMiniGamePlayer->grip > 1.0f) {
            gMiniGamePlayer->grip = 1.0f;
        }
    }
    if (gMiniGameRival->grip < 1.0f) {
        gMiniGameRival->grip += 1.0f / 300.0f;
        if (gMiniGameRival->grip > 1.0f) {
            gMiniGameRival->grip = 1.0f;
        }
    }
    if (gMiniGameArm.lean >= 0.0f) {
        ChrObjSetMotionNumberMiniGame(gMiniGamePlayerActor->model, 0x81);
        ChrObjSetMotionNumberMiniGame(gMiniGameRivalActor->model, 0x82);
        scale = gMiniGameArm.lean * 0.1;
    } else {
        ChrObjSetMotionNumberMiniGame(gMiniGamePlayerActor->model, 0x82);
        ChrObjSetMotionNumberMiniGame(gMiniGameRivalActor->model, 0x81);
        scale = gMiniGameArm.lean * -0.1;
    }
    if (scale > 30.0f) {
        scale = 30.0f;
    }
    ChrObjSetMotionFrameMiniGame(gMiniGamePlayerActor->model, scale);
    ChrObjSetMotionFrameMiniGame(gMiniGameRivalActor->model, scale);
}

void MiniGameDrawMarks(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        MiniGameQuadDraw(&gMiniGameQuads[i]);
    }
    if (gMiniGameLevel != 0) {
        if (gMiniGameWins[0] > 0) {
            gMiniGameQuads[9].x = 177.0f;
            gMiniGameQuads[9].y = 340.0f;
            MiniGameQuadDraw(&gMiniGameQuads[9]);
        }
        if (gMiniGameWins[0] >= 2) {
            gMiniGameQuads[9].x = 209.0f;
            MiniGameQuadDraw(&gMiniGameQuads[9]);
        }
    }
    if (gMiniGameWins[1] > 0) {
        gMiniGameQuads[9].x = 177.0f;
        gMiniGameQuads[9].y = 40.0f;
        MiniGameQuadDraw(&gMiniGameQuads[9]);
    }
    if (gMiniGameWins[1] >= 2) {
        gMiniGameQuads[9].x = 209.0f;
        MiniGameQuadDraw(&gMiniGameQuads[9]);
    }
}

void MiniGameGaugesDraw(void) {
    TexVertex *quad;
    TexVertex *quads;
    u32 i;
    f32 width;

    quads = gMiniGameGaugeFrameVerts;
    for (i = 0; i < 3; i++) {
        f32 *y = &gMiniGameGaugeFrameTops[i];

        quad = quads;
        do {
            quad[0].y = quad[2].y = *y;
            quad[3].y = quad[1].y = *y + 32.0f;
            (*(void (**)(TexVertex *, s32, s32, s32)) njDrawTextureSlot)(quad, 4, 100, 1);
            quad += 4;
        } while (quad < &quads[12]);
    }
    width = gMiniGamePlayer->power * gMiniGamePlayer->grip * 2.2745099f;
    gFieldBarSlideVerts[6].x = width + 30.0f;
    gFieldBarSlideVerts[7].x = width + 30.0f;
    (*(void (**)(GaugeVertex *, s32, s32)) njDrawPolygonSlot)(&gFieldBarSlideVerts[4], 4, 1);
    width = gMiniGamePlayer->stamina * 0.0088502327f;
    gFieldBarSlideVerts[10].x = width + 30.0f;
    gFieldBarSlideVerts[11].x = width + 30.0f;
    (*(void (**)(GaugeVertex *, s32, s32)) njDrawPolygonSlot)(&gFieldBarSlideVerts[8], 4, 1);
    width = gMiniGameRival->power * gMiniGameRival->grip * 2.2745099f;
    gFieldBarSlideVerts[14].x = width + 30.0f;
    gFieldBarSlideVerts[15].x = width + 30.0f;
    (*(void (**)(GaugeVertex *, s32, s32)) njDrawPolygonSlot)(&gFieldBarSlideVerts[12], 4, 1);
}

void FieldBarSlideDraw(void) {
    GaugeVertex *v;
    f32 t;
    f32 x;
    s32 alpha;
    s32 color;
    f32 offset;
    if (gFieldBarSlideFrame < 31) {
        t = gFieldBarSlideFrame;
        v = gFieldBarSlideVerts;
        offset = 319.0f - (t * 10.0f);
        x = offset;
        v[2].x = x;
        v[3].x = x;
        alpha = __fixunssfsi(__builtin_fabsf(t * 10.0f) * 0.8f);
        if (((u32) alpha) >= 0x100) {
            alpha = 0xFF;
        }
        color = 0x7FFFFFFF;
        color -= alpha << 8;
        offset = t * (-10.0f);
        color -= alpha << 16;
        v[2].color = color;
        v[3].color = color;
        x = 319.0f - offset;
        v[22].x = x;
        v[23].x = x;
        alpha = __fixunssfsi(__builtin_fabsf(offset) * 0.8f);
        if (((u32) alpha) >= 0x100) {
            alpha = 0xFF;
        }
        color = 0x7FFFFFFF;
        color -= alpha;
        color -= alpha << 8;
        v[22].color = color;
        v[23].color = color;
        ((void (*)(GaugeVertex *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 1);
        ((void (*)(GaugeVertex *, s32, s32)) (*((s32 *) 0x1005E4)))(&v[20], 4, 1);
    }
}

void MiniGameRoundReset(void) {
    f32 frame;

    gMiniGameArm.lean = 0.0f;
    gMiniGameArmBoost = 6.0f;
    gMiniGamePlayer->stamina = 65535.0f;
    gMiniGamePlayer->goal = 0.0f;
    gMiniGamePlayer->power = 0.0f;
    gMiniGameSoundCount = 0;
    gMiniGameSoundDelay = 0;
    gMiniGameFallSoundDone = 0;
    gMiniGameEmptySoundDone = 0;
    gMiniGameSoundTimer = 0;
    gFieldBarSlideFrame = 0;
    gMiniGameGoTimer = 0;
    gMiniGameBoostTimer = 0;
    gMiniGameClockMinutes = 0;
    gMiniGameClockSeconds = 0;
    gMiniGameClockFrames = 0;
    gMiniGameStartTiming = 0;
    gMiniGamePlayer->bonus = 0;
    frame = gMiniGameArm.lean;
    ChrObjSetMotionFrameMiniGame(gMiniGamePlayerActor->model, frame);
    gMiniGameRival->stamina = 65535.0f;
    gMiniGameRival->goal = frame;
    gMiniGameRival->power = frame;
    gMiniGameRival->bonus = 0;
    ChrObjSetMotionFrameMiniGame(gMiniGameRivalActor->model, frame);
    gMiniGameSound = SndAlloc(0x6C2);
}

void MiniGameSetup(void) {
    MiniActor *actor;
    s32 i;

    gMiniGamePlayer = &gMiniGamePullers[0];
    gMiniGameRival = &gMiniGamePullers[1];
    gMiniGameResult = -1;
    gMiniGameRound = 0;
    gMiniGameWins[1] = gMiniGameWins[0] = 0;
    gMiniGamePlayer->drain = gMiniGamePlayerDrainByLevel[gMiniGameLevel];
    gMiniGameRival->drain = gMiniGameRivalDrainByLevel[gMiniGameLevel];
    gMiniGameRivalPhase = 2;
    gMiniGameRivalPhaseTimer = 30;
    FieldMapKeptTablesLoad(1);

    gMiniGamePlayerActor = PartyGetMemberById(1);
    gMiniGamePlayerActor->flags |= 0x40;
    ChrObjSetMotionNumberMiniGame(gMiniGamePlayerActor->model, 0x81);
    ChrObjSetFlagsMiniGame(gMiniGamePlayerActor->model, 0x400, 1);
    ChrObjSetFlagsMiniGame(gMiniGamePlayerActor->model, 0x1000, 0);
    ChrObjSetMotionFrameMiniGame(gMiniGamePlayerActor->model, 0.0f);
    gMiniGameBystander = PartyGetMemberById(2);
    gMiniGameRivalActor = ChrTenantFindById(0x65);
    gMiniGameRivalActor->flags |= 0x40;
    ChrObjSetMotionNumberMiniGame(gMiniGameRivalActor->model, 0x81);
    ChrObjSetFlagsMiniGame(gMiniGameRivalActor->model, 0x400, 1);
    ChrObjSetFlagsMiniGame(gMiniGameRivalActor->model, 0x1000, 0);
    ChrObjSetMotionFrameMiniGame(gMiniGameRivalActor->model, 0.0f);
    for (i = 0; i < 3; i++) {
        gMiniGameSavedPositions[0][i] = gMiniGamePlayerActor->model->pos[i];
        gMiniGameSavedPositions[1][i] = gMiniGameRivalActor->model->pos[i];
    }
    gMiniGameSavedAngles[0] = gMiniGamePlayerActor->angle;
    gMiniGameSavedAngles[1] = gMiniGameRivalActor->angle;
    if (gMiniGameLevel != 0) {
        for (i = 1; i < 4; i++) {
            actor = PartyMemberGet(i);
            if (actor != NULL) {
                actor->flags ^= 1;
            }
        }
    }
    gMiniGamePlayerActor->model->pos[0] = 0.0f;
    gMiniGamePlayerActor->model->pos[1] = 0.0f;
    gMiniGamePlayerActor->model->pos[2] = 60.0f;
    gMiniGamePlayerActor->angle = 0;
    gMiniGameRivalActor->model->pos[0] = 0.0f;
    gMiniGameRivalActor->model->pos[1] = 0.0f;
    gMiniGameRivalActor->model->pos[2] = -60.0f;
    gMiniGameRivalActor->angle = 0x8000;
    if (gMiniGameLevel == 0) {
        gMiniGameBystander->model->pos[0] = -190.0f;
        gMiniGameBystander->model->pos[1] = 0.0f;
        gMiniGameBystander->model->pos[2] = 130.0f;
        gMiniGameBystander->angle = -0x2AAA;
    }
    actor = PartyGetMemberById(9);
    if (actor != NULL) {
        actor->flags &= ~1;
    }
}

f32 RandSpreadMiniGame(f32 fparg0) {
    return (((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) - 0.5f) * (2.0f * fparg0);
}

f32 RandScaleMiniGame(f32 fparg0) {
    return (f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f * fparg0;
}

void MiniGameQuadDraw(QuadDesc *q) {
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
    (v + 0)->z = z;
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

void MiniGameSetScales(void) {
    s32 step = abs(gMiniGameStartTiming - 2);

    if (step >= 7) {
        gMiniGamePlayer->grip = 0.5f;
        gMiniGameRival->grip = 1.0f;
    } else {
        switch (step) {
        case 6:
            gMiniGamePlayer->grip = 0.6f;
            gMiniGameRival->grip = 1.0f;
            break;
        case 5:
            gMiniGamePlayer->grip = 0.7f;
            gMiniGameRival->grip = 1.0f;
            break;
        case 4:
            gMiniGamePlayer->grip = 0.8f;
            gMiniGameRival->grip = 1.0f;
            break;
        case 3:
            gMiniGamePlayer->grip = 0.9f;
            gMiniGameRival->grip = 1.0f;
            break;
        case 2:
            gMiniGamePlayer->grip = 1.0f;
            gMiniGameRival->grip = 0.9f;
            break;
        case 1:
            gMiniGamePlayer->grip = 1.0f;
            gMiniGameRival->grip = 0.7f;
            break;
        case 0:
            gMiniGamePlayer->grip = 1.0f;
            gMiniGameRival->grip = 0.5f;
            break;
        }
    }
}

void MiniGameSoundUpdate(void) {
    if (gMiniGameSoundCount > 0) {
        if (gMiniGameSoundDelay == 0) {
            SndPlay(SndAlloc(0xDBF), 0xDBF);
            if (--gMiniGameSoundCount > 0) {
                gMiniGameSoundDelay = 7;
            }
        } else {
            gMiniGameSoundDelay--;
        }
    }
    if (gMiniGameState == 0x13) {
        if (gMiniGameFallSoundDone == 0 && gMiniGameArm.lean < -200.0f) {
            SndPlay(SndAlloc(0xDC1), 0xDC1);
            gMiniGameFallSoundDone = 1;
        }
        if (gMiniGameEmptySoundDone == 0 && gMiniGamePlayer->stamina < 1.0f) {
            SndPlay(SndAlloc(0xDC2), 0xDC2);
            gMiniGameEmptySoundDone = 1;
        }
        if (240.0f < gMiniGamePlayer->power) {
            if (++gMiniGameSoundTimer > 60) {
                SndPlay(SndAlloc(0xDC3), 0xDC3);
                gMiniGameSoundTimer = -90;
            }
        } else if (gMiniGameSoundTimer > 0) {
            gMiniGameSoundTimer--;
        } else if (gMiniGameSoundTimer < 0) {
            gMiniGameSoundTimer++;
        }
    }
}
