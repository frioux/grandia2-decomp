/*
 * The field camera: its scripts, following the party, the player's turning,
 * tilting and zooming, and the matrices it hands to the renderer.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_gph.h"
#include "field_camera.h"
#include "ninja.h"
#include "field_pad.h"

#pragma cc 991111-01
#define RAD_TO_ANG(n) ((n) * 65536.0 / (2.0 * 3.141592))

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    Vec position;
    u8 pad14[0x34];
    Vec delta;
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
} S20F3F0_arg0;

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

typedef struct {
    u8 pad0[0x24];
    void *model;
} S2112C0Obj;

typedef struct {
    u8 pad0[0x24];
    void *object;
} Actor;

typedef struct  {
    s32 unk0;
    f32 distance;
    f32 width;
} S239E28;

typedef struct FldPath {
    s16 id;
    s16 nodeStart;
    s16 nodeCount;
    s16 eventStart;
    s16 eventCount;
    u8 padA[2];
} FldPath;

typedef struct {
    s32 unk0;
    u8 pad4[0x24];
} S2126F0Entry;

typedef struct {
    u8 pad0[0x18];
    S2126F0Entry entries[3];
} S2126F0List;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} S2126F0A;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} S2126F0B;

typedef struct {
    f32 distance;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} S23AEE0;

typedef struct {
    s32 unk0;
    S23AEE0 state;
} S239E282;

typedef struct  {
    f32 unk0;
    f32 pitch;
    f32 yaw;
    f32 roll;
    u8 flags;
} S212908Preset;

typedef struct  {
    u8 pad0[4];
    s32 flags;
    u8 pad8[4];
    f32 turn;
    u8 pad10[0x14];
    f32 pitch;
    f32 yaw;
    f32 roll;
    f32 distance;
} S212908Room;

typedef struct  {
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} S212908Copy;

typedef struct {
    s32 unk0;
    union {
        S212908Copy copy;
        f32 scale;
    } u;
} S212908Block;

typedef struct {
    f32 dist;
    f32 width;
    f32 height;
    f32 centreX;
    f32 centreY;
} Screen;

typedef struct {
    f32 unk0;
    Screen base;
    Screen zoomed;
    f32 aspect;
} FieldScreen;

/* what njSetCamera takes: FieldCamera's fields from eye on */
typedef struct {
    NJS_VECTOR eye;
    NJS_VECTOR dir;
    s32 rest[10];
} CameraView;

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} S249298;

typedef struct CamScrTable {
    s32 count;
    s32 offs[1];
} CamScrTable;

typedef struct {
    s32 unk0;
    s32 flags;
    u8 pad8[8];
    f32 angle;
} S214050;

typedef struct {
    u8 pad0[0x10];
    f32 min;
    f32 max;
} S2140502;

typedef struct {
    s32 unk0;
    s32 flags;
    u8 pad8[8];
    f32 min;
    f32 max;
} S2140503;

extern Motion *ChrModelGetMotion(Animated *, s16);
/* the camera script interpreter */
extern s32 gCamScrWait;          /* frames the script waits */
extern s32 gCamScrAbortScript[];
extern s32 gCamScrState16Script[];
extern s32 gCamScrState17Script[];
extern s32 *gCamScrPc;         /* the next script word */
extern s32 gCamScrFlags;          /* script flags */
extern s8 gCamTiltEnabled;
extern s32 gCamScrStartZoom;
extern s32 gCamScrMapZoom;
extern CamScrInterp D_249078[3];
extern CamScrInterp D_2490A0;
extern CamScrInterp D_2490C8;
extern CamScrInterp D_2490F0[3];
extern CamScrInterp D_249118;
extern CamScrInterp D_249140;
extern CamScrInterp D_249168;
extern CamScrInterp D_249190[3];
extern CamScrInterp D_2491B8;
extern CamScrInterp D_2491E0;
extern CamScrInterp D_249208;
extern CamScrInterp D_249230;
extern CamScrPath D_249258;
extern CamScrPath D_249278;
extern u8 *FldCamConfigGet(void);
extern s16 FieldCamGetZoomMode(void);
extern s32 EvtFlagSetByType(s16, s16, s32);
extern s32 FldMoveCmdLightPulse(s32 *, f32, f32);
extern S2112C0Obj *PartyMemberGet(s32);
extern s32 gCamScrStartPitch;
extern s32 gCamScrStartYaw;
extern s32 gCamScrStartRoll;
extern s32 gCamScrMapPitch;
extern s32 gCamScrMapYaw;
extern s32 gCamScrMapRoll;
extern f32 gCamScrStartClipNear;
extern f32 gCamScrStartClipFar;
extern f32 gCamScrMapClipNear;
extern f32 gCamScrMapClipFar;
extern f32 gCamScrStartDist;
extern f32 gCamScrMapDist;
extern S239E28 gFieldDisplay;
extern FldPath *fldPathTable;
extern s32 fldPathCount;
s32 MapPathBuild(FldPath *);
extern s32 gCamLockFlags;
extern S23AEE0 gCamDefaultScreen;
extern s32 gCamPitchLow;
extern s32 gCamEntryYawOffset;
extern u8 *gFieldArgData;
extern s32 gFieldProgramArg;
extern s32 gCamZoomPresets[];
extern s32 gCamPitchHigh;
extern s32 camScrState;
extern f32 gCamScreen;
extern void *MapEntranceGetCurrent(void);
extern void EvtSystemFlagSet(s32, s32, s32);
extern void *PartyLeaderGetPosition();
extern u8 gCamFieldEye[];
extern u8 D_00239DC8[];
extern f32 gCamScreenWidth;
extern f32 gCamTiltFrames;
extern f32 gCamTurnSpeed;
extern f32 gCamTurnTriggerR;
extern f32 gCamTurnTriggerL;
extern s32 __fixunssfsi(f32);
extern s32 gCamTiltMode;
extern s32 gCamMatrixStack;
extern f32 gCamLastLookAtX;
extern f32 gCamLastLookAtY;
extern f32 gCamLastLookAtZ;
extern NJS_MATRIX gCamYawMatrix;
extern NJS_VECTOR gCamForwardAxis;
extern NJS_VECTOR gCamForward;
extern CameraView gCamShakenView;
extern S249298 gCamScaledScreen;
extern f32 gCamZoom;
extern s32 DebugGetMode();
extern void DebugMoveLeaderHeight();
extern s32 gFieldInputLock;
extern s8 gCamLimitsEnabled;
extern s32 gCamScrStartId;
extern s32 camScrTable;
extern s32 ScriptFlagTestBit(s32, s32, s32);

f32 CamScrArgFloat(s32 arg0);
void CamScrSetMove(FieldCamera *camera, s32 axis, s32 value);
void CamScrSetPos(FieldCamera *camera, s32 axis, s32 value);
void CamScrSetTurn(FieldCamera *camera, s32 axis, s32 value);
void CamScrSetClip(FieldCamera *camera, s32 axis, s32 value);
void CamScrMoveInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
void CamScrTurnInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
void CamScrZoomInterpStart(CamScrInterp *tween, CamScrInterpCmd *cmd, FieldCamera *camera);
void CamScrPosInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
void CamScrPersInterpStart(CamScrInterp *out, CamScrInterpCmd *in, FieldCamera *camera);
void CamScrLengthInterpStart(CamScrInterp *tween, CamScrInterpCmd *cmd, FieldCamera *camera);
f32 CamScrInterpStep(CamScrInterp *tween);
void CamSetFov(FieldCamera *cam, f32 degrees);
void CamScrPathStart(CamScrPath *arg0, s16 arg1);
f32 CamAngleWrap180(f32 a);
void CamScrReset(void *arg0);
FieldCamera *CamGet(void);
void CamLockSet(s32 arg0, s32 arg1);
f32 CamFovDistance(s32 arg0);
void CamPadTurn(CamPad *pad, FieldCamera *cam);
void CamPadTurnReset(void);
void CamApply(FieldCamera *camera);
s32 CamTiltModeGet(void);
void CamTiltModeSet(void);
void CamTiltModeClear(void);
void CamScrUpdate(void);
void CamScrApplyLimits(void);
f32 CamScrClampYaw(f32 angle);
f32 CamEdgeFade(void);

s32 CamTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirCam(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirCam(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirCam(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirCam(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirCam(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirCam(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointCam(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointCam(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWCam(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleCam(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidCam(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddCam(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubCam(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulCam(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Cam(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyCam(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterCam(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeCam(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossCam(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotCam(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisCam(f32 *in, f32 *out) {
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

void ObjMoveToCam(Mover *mover, Vec *to) {
    MoveTo(mover, to->x, to->y, to->z);
}

void ObjMoveToXYZCam(S20F3F0_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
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
void ObjSetRotationCam(FieldObj *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjSetRotationXYZCam(FieldObj *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleCam(FieldObj *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleCam(FieldObj *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZCam(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionCam(FieldObj *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZCam(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationCam(FieldObj *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetRotationXYZCam(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleCam(FieldObj *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleCam(FieldObj *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZCam(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateCam(FieldObj *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZCam(FieldObj *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitCam(FieldObj *object, f32 *center, f32 *degrees) {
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

void ObjScaleByCam(FieldObj *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZCam(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetAlphaCam(FieldObj2 *object, s8 alpha) {
    object->alpha = alpha;
}

void ChrObjGetAlphaCam(FieldObj2 *object, s32 *alpha) {
    *alpha = object->alpha;
}

void ChrObjSetPositionCam(FieldObj2 *object, f32 *pos) {
    object->pos[0] = pos[0];
    object->pos[1] = pos[1];
    object->pos[2] = pos[2];
}

void ChrObjSetPositionXYZCam(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ChrObjSetRotationCam(FieldObj2 *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ChrObjSetRotationXYZCam(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ChrObjSetAngleCam(FieldObj2 *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ChrObjSetScaleCam(FieldObj2 *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ChrObjSetScaleXYZCam(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ChrObjGetPositionCam(FieldObj2 *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ChrObjGetPositionXYZCam(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ChrObjGetRotationCam(FieldObj2 *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetRotationXYZCam(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetAngleCam(FieldObj2 *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ChrObjGetScaleCam(FieldObj2 *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ChrObjGetScaleXYZCam(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ChrObjTranslateCam(FieldObj2 *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ChrObjTranslateXYZCam(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ChrObjOrbitCam(FieldObj2 *object, f32 *center, f32 *degrees) {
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

void ChrObjScaleByCam(FieldObj2 *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ChrObjScaleByXYZCam(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetMotionCam(FieldObj2 *object, s16 motion, f32 frame) {
    object->motion = motion;
    object->frame = frame;
}

void ChrObjSetMotionNumberCam(FieldObj2 *object, s16 motion) {
    object->motion = motion;
}

f32 ChrObjGetMotionFrameCam(FieldObj2 *object) {
    return object->frame;
}

void ChrObjSetMotionFrameCam(FieldObj2 *object, f32 frame) {
    object->frame = frame;
}

/* holds the motion on its last frame */
void ChrObjMotionHoldEndCam(FieldObj2 *object) {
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

f32 ChrObjMotionLastFrameCam(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ChrObjSetFlagsCam(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->flags |= flags;
    } else {
        object->flags &= ~flags;
    }
}

void ChrObjSetFlags2Cam(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->motion |= flags;
    } else {
        object->motion &= ~flags;
    }
}

static inline s32 TurnAngle(CamScrInterp *interp) {
    double full = 360.0;
    f32 degrees = CamScrInterpStep(interp);

    if (degrees >= full) {
        degrees -= full;
    } else if (degrees < 0.0f) {
        degrees += full;
    }
    return degrees * 65536.0 / 360.0;
}

static inline void SetPath(CamScrPath *path) {
    CamScrPathStart(path, ((s16 *) gCamScrPc)[2]);
    path->x = CamScrArgFloat(gCamScrPc[2]);
    path->y = CamScrArgFloat(gCamScrPc[3]);
    path->z = CamScrArgFloat(gCamScrPc[4]);
    gCamScrPc += 5;
}

u32 CamScrExec(u32 state, FieldCamera *camera, s32 *script) {
    u32 ret;
    s32 v;
    f32 f;

    ret = 2;
    switch (state) {
    case 1:
        gCamScrPc = script;
        CamScrReset(camera);
        break;
    case 0:
    case 3:
    case 4:
        return state;
    case 16:
        gCamScrPc = gCamScrState16Script;
        CamScrReset(camera);
        break;
    case 17:
        gCamScrPc = gCamScrState17Script;
        CamScrReset(camera);
        break;
    case 2:
    default:
        break;
    }

    if (gCamScrFlags & 1) {
        gCamScrWait = 0;
        gCamScrPc = gCamScrAbortScript;
    }

    while (gCamScrWait == 0) {
        if (*gCamScrPc == 0x1FFFF) {
            s16 kind = FieldCamGetZoomMode();
            s32 flags = *(s32 *) (FldCamConfigGet() + 4);

            if (flags & 1) {
                if (flags & 8) {
                    gCamTiltEnabled = 1;
                }
            } else if (kind != 1) {
                gCamTiltEnabled = 1;
            }
            CamLockSet(0, 0);
            ret = 0;
            CamLockSet(1, 0);
            gCamScrWait = 0;
            camera->flags |= 8;
            gCamScrFlags &= ~0xFF;
            break;
        } else if (*gCamScrPc == 0x1FFFE) {
            gCamScrWait = 0;
            ret = 0;
            gCamScrFlags &= ~0xFF;
            break;
        } else if (*gCamScrPc == 0x10011) {
            CamScrSetMove(camera, 0, gCamScrPc[1]);
            CamScrSetMove(camera, 1, gCamScrPc[2]);
            CamScrSetMove(camera, 2, gCamScrPc[3]);
            gCamScrPc += 4;
        } else if (*gCamScrPc == 0x10012) {
            CamScrSetPos(camera, 0, gCamScrPc[1]);
            CamScrSetPos(camera, 1, gCamScrPc[2]);
            CamScrSetPos(camera, 2, gCamScrPc[3]);
            gCamScrPc += 4;
        } else if (*gCamScrPc == 0x10013) {
            CamScrSetTurn(camera, 0, gCamScrPc[1]);
            CamScrSetTurn(camera, 1, gCamScrPc[2]);
            CamScrSetTurn(camera, 2, gCamScrPc[3]);
            gCamScrPc += 4;
        } else if (*gCamScrPc == 0x10014) {
            CamScrSetClip(camera, 0, gCamScrPc[1]);
            CamScrSetClip(camera, 1, gCamScrPc[2]);
            CamScrSetClip(camera, 2, gCamScrPc[3]);
            gCamScrPc += 4;
        } else if (*gCamScrPc == 0x10015) {
            v = gCamScrPc[1];
            if (v == CAM_SCR_SAVESTART) {
                camera->zoom = *(f32 *) &gCamScrStartZoom;
            } else if (v == CAM_SCR_SAVEMAP) {
                camera->zoom = *(f32 *) &gCamScrMapZoom;
            } else {
                camera->zoom = CamScrArgFloat(v);
            }
            gCamScrPc += 2;
        } else if (*gCamScrPc == 0x10021) {
            gCamScrWait = gCamScrPc[1];
            if (gCamScrWait < 0) {
                gCamScrWait = 0;
            }
            gCamScrPc += 2;
        } else if (*gCamScrPc == 0x10022) {
            EvtFlagSetByType(1, 0xF0, gCamScrPc[1]);
            gCamScrPc += 2;
        } else if (*gCamScrPc == 0x10023) {
            FldMoveCmdLightPulse(gCamScrPc + 1, gCamScrPc[5], gCamScrPc[4]);
            gCamScrPc += 6;
        } else if (*gCamScrPc == 0x10025) {
            FldMoveCmdLightPulse(gCamScrPc + 1, CamScrArgFloat(gCamScrPc[5]), CamScrArgFloat(gCamScrPc[4]));
            gCamScrPc += 6;
        } else if (*gCamScrPc == 0x10024) {
            if (!(gCamScrFlags & 2)) {
                ret = 3;
                v = 0;          /* matching quirk: keeps the branch a branch */
            }
            gCamScrPc += 1;
            break;
        } else if (*gCamScrPc == 0x10043) {
            CamScrPersInterpStart(&D_249208, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == 0x10031) {
            CamScrMoveInterpStart(&D_249078[0], 0, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == 0x10032) {
            CamScrMoveInterpStart(&D_2490A0, 1, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == 0x10033) {
            CamScrMoveInterpStart(&D_2490C8, 2, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == 0x10034) {
            CamScrTurnInterpStart(&D_2490F0[0], 0, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 7;
        } else if (*gCamScrPc == 0x10035) {
            CamScrTurnInterpStart(&D_249118, 1, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 7;
        } else if (*gCamScrPc == 0x10036) {
            CamScrTurnInterpStart(&D_249140, 2, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 7;
        } else if (*gCamScrPc == 0x10037) {
            CamScrZoomInterpStart(&D_249168, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == 0x10051) {
            CamScrPosInterpStart(&D_249190[0], 0, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == 0x10052) {
            CamScrPosInterpStart(&D_2491B8, 1, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == 0x10053) {
            CamScrPosInterpStart(&D_2491E0, 2, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == 0x10054) {
            CamScrLengthInterpStart(&D_249230, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == 0x10061) {
            SetPath(&D_249258);
        } else if (*gCamScrPc == 0x10062) {
            SetPath(&D_249278);
        } else if (*gCamScrPc == 0x10046) {
            if (gCamScrPc[1] == 0) {
                camera->flags &= ~2;
            } else {
                camera->flags |= 2;
            }
            gCamScrPc += 2;
        } else if (*gCamScrPc == 0x10047) {
            if (gCamScrPc[1] == 0) {
                gCamTiltEnabled = 0;
            } else {
                gCamTiltEnabled = 1;
            }
            gCamScrPc += 2;
        } else if (*gCamScrPc == 0x10048) {
            f32 height = CamScrArgFloat(gCamScrPc[1]);
            u8 *room = FldCamConfigGet();

            *(f32 *) (room + 0x10) = height;
            *(f32 *) (room + 0x14) = height;
            gCamScrPc += 2;
        } else if (*gCamScrPc == 0x10001) {
            gCamScrPc += 1;
        } else {
            camera->flags = 0;
            ret = 4;
            gCamScrWait = 0;
            break;
        }
    }

    if (gCamScrWait > 0) {
        gCamScrWait--;
        if (D_249078[0].active) {
            camera->lookAt[0] = CamScrInterpStep(&D_249078[0]);
        }
        if (D_249078[1].active) {
            camera->lookAt[1] = CamScrInterpStep(&D_249078[1]);
        }
        if (D_249078[2].active) {
            camera->lookAt[2] = CamScrInterpStep(&D_249078[2]);
        }
        if (D_2490F0[0].active) {
            camera->pitch = TurnAngle(&D_2490F0[0]);
        }
        if (D_2490F0[1].active) {
            camera->yaw = TurnAngle(&D_2490F0[1]);
        }
        if (D_2490F0[2].active) {
            camera->roll = TurnAngle(&D_2490F0[2]);
        }
        if (D_249168.active) {
            camera->zoom = CamScrInterpStep(&D_249168);
        }
        if (D_249190[0].active) {
            camera->eye[0] = CamScrInterpStep(&D_249190[0]);
        }
        if (D_249190[1].active) {
            camera->eye[1] = CamScrInterpStep(&D_249190[1]);
        }
        if (D_249190[2].active) {
            camera->eye[2] = CamScrInterpStep(&D_249190[2]);
        }
        if (D_249208.active) {
            CamSetFov(camera, CamScrInterpStep(&D_249208));
        }
        if (D_249230.active) {
            camera->dist = CamScrInterpStep(&D_249230);
        }
        if (D_249258.active) {
            if (D_249258.type == 0) {
                camera->lookAt[0] = mapPathWork->small[D_249258.idx].x[D_249258.frame] + D_249258.x;
                camera->lookAt[1] = mapPathWork->small[D_249258.idx].y[D_249258.frame] + D_249258.y;
                camera->lookAt[2] = mapPathWork->small[D_249258.idx].z[D_249258.frame] + D_249258.z;
            } else {
                camera->lookAt[0] = mapPathWork->big[D_249258.idx].x[D_249258.frame] + D_249258.x;
                camera->lookAt[1] = mapPathWork->big[D_249258.idx].y[D_249258.frame] + D_249258.y;
                camera->lookAt[2] = mapPathWork->big[D_249258.idx].z[D_249258.frame] + D_249258.z;
            }
            if (++D_249258.frame >= D_249258.count) {
                D_249258.active = 0;
                if (D_249258.type == 0) {
                    mapPathWork->smallUsed[D_249258.idx] = 0;
                } else {
                    mapPathWork->bigUsed[D_249258.idx] = 0;
                }
            }
        }
        if (D_249278.active) {
            /* the original tests the other path's type here */
            if (D_249258.type == 0) {
                camera->eye[0] = mapPathWork->small[D_249278.idx].x[D_249278.frame] + D_249278.x;
                camera->eye[1] = mapPathWork->small[D_249278.idx].y[D_249278.frame] + D_249278.y;
                camera->eye[2] = mapPathWork->small[D_249278.idx].z[D_249278.frame] + D_249278.z;
            } else {
                camera->eye[0] = mapPathWork->big[D_249278.idx].x[D_249278.frame] + D_249278.x;
                camera->eye[1] = mapPathWork->big[D_249278.idx].y[D_249278.frame] + D_249278.y;
                camera->eye[2] = mapPathWork->big[D_249278.idx].z[D_249278.frame] + D_249278.z;
            }
            if (++D_249278.frame >= D_249278.count) {
                D_249278.active = 0;
                if (D_249278.type == 0) {
                    mapPathWork->smallUsed[D_249278.idx] = 0;
                } else {
                    mapPathWork->bigUsed[D_249278.idx] = 0;
                }
            }
        }
    }
    return ret;
}

f32 CamScrArgFloat(s32 arg0) {
    return (*(f32 *)&arg0);
}

void CamScrSetMove(FieldCamera *camera, s32 axis, s32 value) {
    f32 v = CamScrArgFloat(value);
    f32 pos[4];

    if (value == CAM_SCR_KEEP) {
        return;
    }
    if (value == CAM_SCR_PLAYER) {
        ObjGetPositionCam(PartyMemberGet(0)->model, pos);
        switch (axis) {
        case 0:
            camera->lookAt[0] = pos[0];
            break;
        case 1:
            camera->lookAt[1] = pos[1] + 180.0f;
            break;
        case 2:
            camera->lookAt[2] = pos[2];
            break;
        }
    } else {
        switch (axis) {
        case 0:
            camera->lookAt[0] = v;
            break;
        case 1:
            camera->lookAt[1] = v;
            break;
        case 2:
            camera->lookAt[2] = v;
            break;
        }
    }
}

void CamScrSetPos(FieldCamera *camera, s32 axis, s32 value) {
    f32 v;

    v = CamScrArgFloat(value);
    if (value != CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            camera->eye[0] = v;
            break;
        case 1:
            camera->eye[1] = v;
            break;
        case 2:
            camera->eye[2] = v;
            break;
        }
    }
}

void CamScrSetTurn(FieldCamera *camera, s32 axis, s32 value) {
    f32 v = CamScrArgFloat(value);

    if (value == CAM_SCR_KEEP2) {
        return;
    }
    if (value == CAM_SCR_SAVESTART) {
        switch (axis) {
        case 0:
            camera->pitch = gCamScrStartPitch;
            break;
        case 1:
            camera->yaw = gCamScrStartYaw;
            break;
        case 2:
            camera->roll = gCamScrStartRoll;
            break;
        }
    } else if (value == CAM_SCR_SAVEMAP) {
        switch (axis) {
        case 0:
            camera->pitch = gCamScrMapPitch;
            break;
        case 1:
            camera->yaw = gCamScrMapYaw;
            break;
        case 2:
            camera->roll = gCamScrMapRoll;
            break;
        }
    } else {
        switch (axis) {
        case 0:
            camera->pitch = (v * 65536.0) / 360.0;
            break;
        case 1:
            camera->yaw = (v * 65536.0) / 360.0;
            break;
        case 2:
            camera->roll = (v * 65536.0) / 360.0;
            break;
        }
    }
}

void CamScrSetClip(FieldCamera *camera, s32 axis, s32 value) {
    f32 v = CamScrArgFloat(value);

    if (value == CAM_SCR_KEEP) {
        return;
    }
    if (value == CAM_SCR_SAVESTART) {
        switch (axis) {
        case 1:
            camera->clipNear = gCamScrStartClipNear;
            break;
        case 2:
            camera->clipFar = gCamScrStartClipFar;
            break;
        }
    } else if (value == CAM_SCR_SAVEMAP) {
        switch (axis) {
        case 1:
            camera->clipNear = gCamScrMapClipNear;
            break;
        case 2:
            camera->clipFar = gCamScrMapClipFar;
            break;
        }
    } else {
        switch (axis) {
        case 0:
            CamSetFov(camera, v);
            return;
        case 1:
            camera->clipNear = -v;
            break;
        case 2:
            camera->clipFar = -v;
            break;
        }
    }
}

/* Sets up one axis of a scripted move of the look-at point. */
void CamScrMoveInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera) {
    Vec other;

    if (cmd->from == CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            tween->start = camera->lookAt[0];
            break;
        case 1:
            tween->start = camera->lookAt[1];
            break;
        case 2:
            tween->start = camera->lookAt[2];
            break;
        }
    } else {
        tween->start = CamScrArgFloat(cmd->from);
    }
    if (cmd->to == CAM_SCR_PLAYER) {
        ObjGetPositionCam(((Actor * (*)(s32)) PartyMemberGet)(0)->object, &other);
        switch (axis) {
        case 0:
            tween->end = other.x;
            break;
        case 1:
            tween->end = other.y + 180.0;
            break;
        case 2:
            tween->end = other.z;
            break;
        }
    } else {
        tween->end = CamScrArgFloat(cmd->to);
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    tween->active = 1;
    tween->delta = tween->end - tween->start;
    tween->timer = 1;
    tween->count = 0;
    tween->cur = 0.0f;
}

void CamScrTurnInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera) {
    f32 v;

    if (cmd->from == CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            tween->start = camera->pitch * 360.0 / 65536.0;
            break;
        case 1:
            tween->start = camera->yaw * 360.0 / 65536.0;
            v = tween->start;
            tween->start = CamAngleWrap180(v);
            break;
        case 2:
            tween->start = camera->roll * 360.0 / 65536.0;
            break;
        }
    } else {
        tween->start = CamScrArgFloat(cmd->from);
        if (axis == 1) {
            tween->start = CamAngleWrap180(tween->start);
        }
    }
    if (cmd->to == CAM_SCR_SAVESTART) {
        switch (axis) {
        case 0:
            tween->end = gCamScrStartPitch * 360.0 / 65536.0;
            break;
        case 1:
            tween->end = gCamScrStartYaw * 360.0 / 65536.0;
            break;
        case 2:
            tween->end = gCamScrStartRoll * 360.0 / 65536.0;
            break;
        }
    } else if (cmd->to == CAM_SCR_SAVEMAP) {
        switch (axis) {
        case 0:
            tween->end = gCamScrMapPitch * 360.0 / 65536.0;
            break;
        case 1:
            tween->end = gCamScrMapYaw * 360.0 / 65536.0;
            break;
        case 2:
            tween->end = gCamScrMapRoll * 360.0 / 65536.0;
            break;
        }
    } else {
        v = CamScrArgFloat(cmd->to);
        tween->end = v;
        if (axis == 1) {
            tween->end = CamAngleWrap180(v);
        }
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    switch (cmd->turnDir) {
    case 0:
        if (tween->start <= tween->end) {
            if (tween->end - tween->start > 180.0) {
                tween->end -= 360.0;
            }
        } else {
            if (tween->start - tween->end >= 180.0) {
                tween->end += 360.0;
            }
        }
        break;
    case 1:
        if (tween->start > tween->end) {
            tween->end += 360.0;
        }
        break;
    case 2:
        if (tween->start < tween->end) {
            tween->end -= 360.0;
        }
        break;
    }
    tween->cur = 0.0f;
    tween->delta = tween->end - tween->start;
    tween->active = 1;
    tween->count = 0;
    tween->timer = 1;
}

void CamScrZoomInterpStart(CamScrInterp *tween, CamScrInterpCmd *cmd, FieldCamera *camera) {
    if (cmd->from == CAM_SCR_KEEP) {
        tween->start = camera->zoom;
    } else {
        tween->start = CamScrArgFloat(cmd->from);
    }
    if (cmd->to == CAM_SCR_SAVESTART) {
        tween->end = (*(f32 *) &gCamScrStartZoom);
    } else if (cmd->to == CAM_SCR_SAVEMAP) {
        tween->end = (*(f32 *) &gCamScrMapZoom);
    } else {
        tween->end = CamScrArgFloat(cmd->to);
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    tween->active = 1;
    tween->delta = tween->end - tween->start;
    tween->timer = 1;
    tween->count = 0;
    tween->cur = 0.0f;
}

/* Sets up one axis of a scripted move of the eye. */
void CamScrPosInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera) {
    Vec other;

    if (cmd->from == CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            tween->start = camera->eye[0];
            break;
        case 1:
            tween->start = camera->eye[1];
            break;
        case 2:
            tween->start = camera->eye[2];
            break;
        }
    } else {
        tween->start = CamScrArgFloat(cmd->from);
    }
    if (cmd->to == CAM_SCR_PLAYER) {
        ObjGetPositionCam(((Actor * (*)(s32)) PartyMemberGet)(0)->object, &other);
        switch (axis) {
        case 0:
            tween->end = other.x;
            break;
        case 1:
            tween->end = other.y + 180.0;
            break;
        case 2:
            tween->end = other.z;
            break;
        }
    } else {
        tween->end = CamScrArgFloat(cmd->to);
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    tween->active = 1;
    tween->delta = tween->end - tween->start;
    tween->timer = 1;
    tween->count = 0;
    tween->cur = 0.0f;
}

/* The start of a scripted change of the field of view, in degrees. */
void CamScrPersInterpStart(CamScrInterp *out, CamScrInterpCmd *in, FieldCamera *camera) {
    if (in->from == CAM_SCR_KEEP) {
        out->start = camera->fov * 360.0 / 65536.0;
    } else {
        out->start = CamScrArgFloat(in->from);
    }
    out->end = CamScrArgFloat(in->to);
    out->total = in->total;
    out->period = in->period;
    out->mode = in->mode;
    out->active = 1;
    out->delta = out->end - out->start;
    out->timer = 1;
    out->count = 0;
    out->cur = 0.0f;
}

void CamScrLengthInterpStart(CamScrInterp *tween, CamScrInterpCmd *cmd, FieldCamera *camera) {
    if (cmd->from == CAM_SCR_KEEP) {
        tween->start = camera->dist;
    } else {
        tween->start = CamScrArgFloat(cmd->from);
    }
    if (cmd->to == CAM_SCR_SAVESTART) {
        tween->end = gCamScrStartDist;
    } else if (cmd->to == CAM_SCR_SAVEMAP) {
        tween->end = gCamScrMapDist;
    } else {
        tween->end = CamScrArgFloat(cmd->to);
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    tween->active = 1;
    tween->delta = tween->end - tween->start;
    tween->timer = 1;
    tween->count = 0;
    tween->cur = 0.0f;
}

f32 CamScrInterpStep(CamScrInterp *tween) {
    f32 t;

    tween->count++;
    if (tween->count >= tween->total) {
        tween->active = 0;
        return tween->end;
    }
    tween->timer--;
    if (tween->timer <= 0) {
        t = (f32)tween->count / (f32)tween->total;
        tween->timer = tween->period;
        switch (tween->mode) {
        case 0:
            tween->cur = tween->delta * t;
            break;
        case 1:
            tween->cur = tween->delta * (f32)((-cosf(t * 3.141592) + 1.0f) * 0.5);
            break;
        case 2:
            t = -cosf(t * 1.570796) + 1.0f;
            tween->cur = tween->delta * t;
            break;
        case 3:
            tween->cur = tween->delta * sinf(t * 1.570796);
            break;
        }
    }
    return tween->cur + tween->start;
}

void CamSetFov(FieldCamera *cam, f32 degrees) {
    f32 value;
    s32 angle;
    f32 width;
    f32 distance;
    if (degrees < 5.0) {
        degrees = 5.0f;
    } else
        if (degrees > 140.0) {
        degrees = 140.0f;
    }
    angle = (degrees * 65536.0) / 360.0;
    width = gFieldDisplay.width * 0.5f;
    distance = gFieldDisplay.distance;
    value = cam->dist;
    width *= ((f32 (*)(s32)) (*((s32 *) 0x100A60)))(0x4000 - (angle >> 1));
    cam->fov = angle;
    value = (value / distance) * width;
    gFieldDisplay.distance = width;
    cam->dist = value;
    ((void (*)(s32)) (*((s32 *) 0x1009EC)))(angle);
    ((void (*)(s32 *, s32)) (*((s32 *) 0x100960)))((s32 *) cam->eye, angle);
}

void CamScrPathStart(CamScrPath *arg0, s16 arg1) {
    s32 i;
    s32 found;
    s32 r;

    found = -1;
    for (i = 0; i < fldPathCount; i++) {
        if (fldPathTable[i].id == arg1) {
            found = i;
            break;
        }
    }
    if (found < 0 || (r = MapPathBuild(&fldPathTable[found])) < 0) {
        arg0->active = 0;
        return;
    }
    if (r & 0x10000) {
        arg0->type = 1;
        r &= 0xFF;
        arg0->idx = r;
        arg0->count = mapPathWork->bigUsed[r];
    } else {
        arg0->type = 0;
        r &= 0xFF;
        arg0->idx = r;
        arg0->count = mapPathWork->smallUsed[r];
    }
    arg0->frame = 0;
    arg0->active = 1;
}

void CamScrSaveCamera(s32 arg0) {
    FieldCamera *dst;

    switch (arg0) {
    case 0:
        dst = &D_248F98;
        break;
    case 1:
        dst = &D_249008;
        break;
    default:
        return;
    }
    dst->lookAt[0] = camField.lookAt[0];
    dst->pitch = camField.pitch;
    dst->lookAt[1] = camField.lookAt[1];
    dst->yaw = camField.yaw;
    dst->lookAt[2] = camField.lookAt[2];
    dst->roll = camField.roll;
    dst->dist = camField.dist;
    dst->zoom = camField.zoom;
    dst->clipNear = camField.clipNear;
    dst->clipFar = camField.clipFar;
}

f32 CamAngleWrap180(f32 a) {
    if (a > 0.0f) {
        while (a > 180.0f) {
            a -= 360.0f;
        }
    } else {
        while (a < -180.0f) {
            a += 360.0f;
        }
    }
    return a;
}

void CamScrReset(void *arg0) {
    s32 i;

    CamScrSaveCamera(0);
    for (i = 0; i < 3; i++) {
        (*(S2126F0List *) &D_249078).entries[i].unk0 = 0;
        (*(S2126F0List *) &D_2490F0).entries[i].unk0 = 0;
        (*(S2126F0List *) &D_249190).entries[i].unk0 = 0;
        (*(S2126F0B *) &D_249168).unk18 = 0;
        (*(S2126F0B *) &D_249208).unk18 = 0;
        (*(S2126F0B *) &D_249230).unk18 = 0;
        (*(S2126F0A *) &D_249258).unk14 = 0;
        (*(S2126F0A *) &D_249278).unk14 = 0;
    }
    CamLockSet(0, 1);
    CamLockSet(1, 1);
    *(u16 *) arg0 &= ~8;
    gCamTiltEnabled = 0;
}

s32 CamLockGet(void) {
    return gCamLockFlags;
}

void CamFieldInit(void) {
    (*(void (**)(f32 *))njInitCameraSlot)(camField.eye);
    camField.flags = 8;
    camField.eye[2] = 2400.0f;
    camField.pitch = gCamPitchLow;
    camField.zoom = 1.0f;
    camField.eye[0] = 0.0f;
    camField.eye[1] = 0.0f;
    camField.lookAt[0] = 0;
    camField.lookAt[1] = 0;
    camField.lookAt[2] = 0;
    camField.yaw = 0;
    camField.unk60 = 0;
    camField.unk64 = 0;
    camField.unk68 = 0;
    (*(S239E282 *) &gFieldDisplay).state = gCamDefaultScreen;
    (*(S239E282 *) &gFieldDisplay).state.distance = CamFovDistance(camField.fov);
    (*(void (**)(S23AEE0 *))njSetScreenSlot)(&(*(S239E282 *) &gFieldDisplay).state);
    njSetCameraDepth(camField.eye, -350.0f, -60000.0f);
    CamApply(&camField);
    gCamEntryYawOffset = 0;
}

void CamRoomInit(void) {
    S212908Room *room;
    FieldCamera *camera;
    s32 *target;
    u8 *save;
    s32 saved[3];
    u32 kind;
    u8 *extra;
    save = gFieldArgData;
    room = ((S212908Room * (*)(void)) FldCamConfigGet)();
    if (gFieldProgramArg & 1) {
        saved[0] = *((s32 *) (save + 0x6C));
        saved[1] = *((s32 *) (save + 0x70));
        saved[2] = *((s32 *) (save + 0x74));
    }
    camera = CamGet();
    target = (s32 *) camera->eye;
    njInitCamera(target);
    kind = FieldCamGetZoomMode();
    if (kind < 5) {
        S212908Preset *preset = (S212908Preset *) (&gCamZoomPresets[kind * 5]);
        camera->dist = preset->unk0;
        gCamPitchLow = (preset->pitch * 65536.0) / 360.0;
        gCamPitchHigh = (preset->yaw * 65536.0) / 360.0;
        (*((void (**)(s32 *, s32)) njSetCameraAngleSlot))(target, (s32) ((preset->roll * 65536.0) / 360.0));
        (*(u8 *) &gCamTiltEnabled) = preset->flags & 1;
    }
    camera->flags = 8;
    camera->eye[2] = 2400.0f;
    camera->pitch = gCamPitchLow;
    camera->zoom = 1.0f;
    camera->eye[0] = 0;
    camera->eye[1] = 0;
    camera->lookAt[0] = 0;
    camera->lookAt[1] = 0;
    camera->lookAt[2] = 0;
    camera->yaw = 0;
    ((S212908Block *) ((u8 *) &gFieldDisplay))->u.copy = *((S212908Copy *) ((u8 *) &gCamDefaultScreen));
    *(f32 *) (((u8 *) &gFieldDisplay) + 4) = CamFovDistance(camera->fov);
    if (room->flags & 1) {
        gCamPitchLow = (room->pitch * 65536.0) / 360.0;
        gCamPitchHigh = ((room->pitch + 6.0f) * 65536.0) / 360.0;
        (*((void (**)(s32 *, s32)) njSetCameraAngleSlot))(target, 0xE38);
        CamSetFov(camera, room->distance);
        camera->pitch = gCamPitchLow;
        camera->yaw = (room->yaw * 65536.0) / 360.0;
        camera->zoom = room->roll;
        if (room->flags & 8) {
            (*(u8 *) &gCamTiltEnabled) = 1;
        } else {
            (*(u8 *) &gCamTiltEnabled) = 0;
        }
    } else {
        camera->yaw = (((*(f32 *) &gCamEntryYawOffset) + room->turn) * 65536.0) / 360.0;
    }
    (*((void (**)(f32 *)) njSetScreenSlot))(&gCamScreen);
    (*((void (**)(s32 *, f32, f32)) njSetCameraDepthSlot))(target, -350.0f, -60000.0f);
    camera->unk60 = 0;
    camera->unk64 = 0;
    camera->unk68 = 0;
    CamApply(camera);
    extra = MapEntranceGetCurrent();
    if ((extra != 0) && (!((*((u16 *) (extra + 2))) & 1))) {
        camera->yaw = ((*((f32 *) (extra + 0x10))) * 65536.0) / 360.0;
    }
    if (gFieldProgramArg & 1) {
        camera->pitch = saved[0];
        camera->yaw = saved[1];
        camera->roll = saved[2];
    }
    CamScrApplyLimits();
    CamScrSaveCamera(1);
    camScrState = 0;
    EvtSystemFlagSet(0x18, 0, 0);
    EvtSystemFlagSet(0x18, 1, 0);
    gCamLockFlags = 0;
    CamPadTurnReset();
}

void CamPadTurnUpdate(void) {
    if (!(camField.flags & 1)) {
        CamPadTurn(gFieldPad, &camField);
    }
}

FieldCamera *CamGet(void) {
    return &camField;
}

void CamLockSet(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        gCamLockFlags |= 1 << arg0;
        return;
    }
    gCamLockFlags = (s32) (gCamLockFlags & (~(1 << arg0)));
}

void CamFollowLeader(void) {
    FieldCamera *camera;
    f32 *angles;

    camera = CamGet();
    if (!(gCamLockFlags & 1)) {
        angles = PartyLeaderGetPosition();
        camera->lookAt[0] = angles[0];
        camera->lookAt[1] = angles[1] + 180.0f;
        camera->lookAt[2] = angles[2];
    }
}

u8 *CamGetEye(void) {
    return gCamFieldEye;
}

u8 *func_00212E88(void) {
    return D_00239DC8;
}

void CamPadZoom(CamPad *pad, FieldCamera *camera) {
    f32 dist;
    f32 dist2;
    s16 stick;

    if (pad->held & CAM_PAD_STICK) {
        stick = pad->stickX;
        if (stick >= 0x33) {
            dist = camera->dist;
            camera->dist = dist + (dist * 0.02f);
        }
        if (stick < -0x32) {
            dist2 = camera->dist;
            camera->dist = dist2 - (dist2 * 0.02f);
        }
    }
}

f32 CamFovDistance(s32 arg0) {
    f32 temp_f20;

    temp_f20 = gCamScreenWidth * 0.5f;
    return temp_f20 * njTan(0x4000 - (arg0 >> 1));
}

void CamPadTiltStart(CamPad *pad, FieldCamera *camera) {
    if (CamTiltModeGet() != 1) {
        if (!(pad->unkC & 2)) {
            CamTiltModeSet();
        }
    }
}

void CamTiltFramesSet(f32 value) {
    gCamTiltFrames = value;
}

f32 CamTiltFramesGet(void) {
    return gCamTiltFrames;
}

/* a button's pressure, 0 to 1 */
f32 PadPressureRatio(u32 pressure) {
    return (f32) pressure / 255.0f;
}

void CamTurnSpeedSet(f32 value) {
    gCamTurnSpeed = value;
}

f32 CamTurnSpeedGet(void) {
    return gCamTurnSpeed;
}

void CamPadTurn(CamPad *pad, FieldCamera *cam) {
    f32 angle;
    f32 limit;
    f32 speed;
    f32 t;
    f32 decay = 0.8f;
    angle = (cam->yaw * 360.0) / 65536.0;
    limit = CamEdgeFade();
    speed = gCamTurnSpeed * limit;
    if ((gCamTurnTriggerL * decay) > ((f32) pad->pressureR)) {
        t = PadPressureRatio(__fixunssfsi(gCamTurnTriggerL));
        angle += (t * t) * speed;
        gCamTurnTriggerL *= decay;
        if (gCamTurnTriggerL < 10.0f) {
            gCamTurnTriggerL = 0.0f;
        }
    } else
        if (pad->pressureR > 20) {
        t = PadPressureRatio(pad->pressureR - 20);
        angle += (t * t) * speed;
        gCamTurnTriggerL = pad->pressureR;
    }
    if (((f32) pad->pressureL) < (gCamTurnTriggerR * decay)) {
        t = PadPressureRatio(__fixunssfsi(gCamTurnTriggerR));
        angle -= (t * t) * speed;
        gCamTurnTriggerR *= decay;
        if (gCamTurnTriggerR < 10.0f) {
            gCamTurnTriggerR = 0.0f;
        }
    } else
        if (pad->pressureL > 20) {
        t = PadPressureRatio(pad->pressureL - 20);
        angle -= (t * t) * speed;
        gCamTurnTriggerR = pad->pressureL;
    }
    cam->yaw = (angle * 65536.0) / 360.0;
}

void CamPadTurnReset(void) {
    (*(s32 *) &gCamTurnTriggerL) = 0;
    (*(s32 *) &gCamTurnTriggerR) = 0;
}

void CamPadTilt(CamPad *pad, FieldCamera *camera) {
    s32 v = camera->pitch;

    if (pad->held & CAM_PAD_STICK) {
        if (pad->stickY >= 0x33) {
            v += 0xB6;
        }
        if (pad->stickY < -0x32) {
            v -= 0xB6;
        }
    }
    if (v < -0x8000) {
        v = -0x8000;
    }
    if (v > 0x8000) {
        v = 0x8000;
    }
    camera->pitch = v;
}

void CamTiltStep(CamPad *pad, FieldCamera *camera) {
    f32 rate = gCamTiltFrames;
    if (gCamTiltEnabled == 1) {
        s32 max = gCamPitchHigh;
        s32 min = gCamPitchLow;
        s32 mode = gCamTiltMode;
        s32 step = (max - min) / rate;
        s32 v = camera->pitch;
        s32 d;
        if (mode == 1) {
            d = max - v;
            v += (d > 0) * step;
            if (max < v) {
                v = max;
            }
        } else {
            d = v - min;
            if (d > 0) {
                v -= step;
            }
            if (v < min) {
                v = min;
            }
        }
        camera->pitch = v;
    }
}

void CamMatrixStackInit(void) {
    njInitMatrix(gCamMatrixStack, 0x80, 1);
}

/*
 * Places the camera from where it looks, or turns it to where it looks, and
 * sets it. gCamLastLookAtX to 08 is the point it looked at last.
 */
void CamApply(FieldCamera *camera) {
    CameraView *view = (CameraView *) camera->eye;
    Screen *screen;
    f32 x, y, z, dist;
    f32 dx, dy, dz, length, flat, inv, c, c2;
    NJS_MATRIX unused[2];
    s32 pitch, yaw;

    CamMatrixStackInit();
    gCamForwardAxis.x = 0.0f;
    gCamForwardAxis.y = 0.0f;
    gCamForwardAxis.z = 1.0f;
    (*(void (**)(NJS_MATRIX *)) njUnitMatrixSlot)(&gCamYawMatrix);
    (*(void (**)(NJS_MATRIX *, s32)) njRotateYSlot)(&gCamYawMatrix, camera->yaw);
    (*(void (**)(NJS_MATRIX *, NJS_VECTOR *, NJS_VECTOR *)) njCalcVectorSlot)(&gCamYawMatrix, &gCamForwardAxis,
                                                                              &gCamForward);
    x = camera->lookAt[0];
    y = camera->lookAt[1];
    z = camera->lookAt[2];
    dist = camera->dist;
    pitch = camera->pitch;
    if (camera->flags & 8) {
        double change;
        f32 lastX = gCamLastLookAtX; /* not used, but the disc's code has taken its address */
        f32 lastY = gCamLastLookAtY;
        f32 lastZ = gCamLastLookAtZ;
        change = lastY - y;
        if (change < 0)
            change = -change;
        length = change;
        if (length < 50.0f && length > 10.0f) {
            y = (gCamLastLookAtY + y) * 0.5f;
            x = (gCamLastLookAtX + x) * 0.5f;
            z = (gCamLastLookAtZ + z) * 0.5f;
            gCamLastLookAtY = y;
            gCamLastLookAtX = x;
            gCamLastLookAtZ = z;
        }
    }
    if (!(camera->flags & 2)) {
        view->eye.x = gCamForward.x * njCos(pitch & 0xFFFF) * dist + x;
        view->eye.y = njSin(pitch) * dist + y;
        view->eye.z = gCamForward.z * njCos(pitch) * dist + z;
    }
    if (!(camera->flags & 4)) {
        dx = x - view->eye.x;
        dy = y - view->eye.y;
        dz = z - view->eye.z;
        length = sqrtf(dx * dx + dy * dy + dz * dz);
        if (!(fabsf(length - camera->dist) < 0.01f)) {

            camera->dist = length;
        }
        inv = 1.0f / length;
        view->dir.x = dx * inv;
        view->dir.y = dy * inv;
        view->dir.z = dz * inv;
        if (fabsf(view->dir.y) < 0.99f) {
            flat = sqrtf(dx * dx + dz * dz);
            c = dz / flat;
            if (c > 1.0f) {
                c = 1.0f;
            }
            if (c < -1.0f) {
                c = -1.0f;
            }
            if (dx > 0.0f) {
                yaw = -(s32) RAD_TO_ANG(acosf(-c));
            } else {
                yaw = RAD_TO_ANG(acosf(-c));
            }
            if (abs(camera->yaw - yaw) >= 6) {
                camera->yaw = yaw;
            }
            c2 = flat * inv;
            if (c2 > 1.0f) {
                c2 = 1.0f;
            }
            if (c2 < -1.0f) {
                c2 = -1.0f;
            }
            if (dy >= 0.0f) {
                pitch = -(s32) RAD_TO_ANG(acosf(c2));
            } else {
                pitch = RAD_TO_ANG(acosf(c2));
            }
            if (abs(camera->pitch - pitch) >= 5) {
                camera->pitch = pitch;
            }
        }
    }
    gCamShakenView = *view;
    gCamShakenView.eye.x += *(f32 *) &camera->unk60;
    gCamShakenView.eye.y += *(f32 *) &camera->unk64;
    gCamShakenView.eye.z += *(f32 *) &camera->unk68;
    (*(void (**)(CameraView *)) njSetCameraSlot)(&gCamShakenView);
    (*(Screen *) &gCamDefaultScreen) = (*(FieldScreen *) &gFieldDisplay).base;
    (*(void (**)(Screen *)) njSetScreenSlot)((Screen *) &gCamDefaultScreen);
    screen = &(*(FieldScreen *) &gFieldDisplay).zoomed;
    if (camera->flags & 0x10) {
        njSetAspect(camera->zoom, camera->zoom * (*(FieldScreen *) &gFieldDisplay).aspect);
        (*(FieldScreen *) &gFieldDisplay).zoomed.dist = (*(FieldScreen *) &gFieldDisplay).base.dist;
    } else {
        njSetAspect(1.0f, (*(FieldScreen *) &gFieldDisplay).aspect);
        (*(FieldScreen *) &gFieldDisplay).zoomed.dist = camera->zoom * (*(FieldScreen *) &gFieldDisplay).base.dist;
    }
    screen->width = (*(Screen *) &gCamDefaultScreen).width;
    screen->height = (*(Screen *) &gCamDefaultScreen).height;
    screen->centreX = (*(Screen *) &gCamDefaultScreen).centreX;
    screen->centreY = (*(Screen *) &gCamDefaultScreen).centreY;
    (*(void (**)(f32)) njSetScreenDistSlot)(screen->dist);
    gCamLastLookAtX = x;
    gCamLastLookAtY = y;
    gCamLastLookAtZ = z;
    CamTiltModeClear();
    NO_TAIL_CALL();
}

void CamSetScreenScaled(S249298 *src, f32 scale) {
    gCamScaledScreen = *src;
    gCamZoom = scale;
    gCamScaledScreen.unk4 *= scale;
    (*(void (**)(S249298 *))njSetScreenSlot)(&gCamScaledScreen);
}

void CamZoomStep(FieldCamera *camera) {
    if (gCamTiltEnabled == 1) {
        f32 step = 0.3f / gCamTiltFrames;
        f32 low = 0.8f;
        f32 high = 1.0f;
        f32 zoom = camera->zoom;
        if (gCamTiltMode == 1) {
            zoom -= step;
            if (zoom < low) {
                zoom = low;
            }
        } else {
            zoom += step;
            if (high < zoom) {
                zoom = high;
            }
        }
        camera->zoom = zoom;
    }
}

s32 CamTiltModeGet(void) {
    return gCamTiltMode;
}

void CamTiltModeSet(void) {
    gCamTiltMode = 1;
}

void CamTiltModeClear(void) {
    gCamTiltMode = 0;
}

void CamPadUpdate(void) {
    FieldCamera *camera;

    camera = CamGet();
    CamPadTiltStart(gFieldPad, camera);
    CamPadZoom(gFieldPad, camera);
    CamPadTilt(gFieldPad, camera);
    DebugMoveLeaderHeight();
    if ((gFieldPad->held & CAM_PAD_STICK) && (DebugGetMode() == 0)) {
        CamPadTurnUpdate();
    }
}

void CamUpdate(void) {
    FieldCamera *cam = CamGet();

    do {
        if (gFieldInputLock & 2) {
            CamPadTurnReset();
            break;
        }
        if (!(gCamLockFlags & 2)) {
            CamPadTurnUpdate();
        }
    } while (0);
    CamTiltStep(gFieldPad, cam);
    CamZoomStep(cam);
    CamScrUpdate();
    if (gCamLimitsEnabled != 0 && !(gCamLockFlags & 2)) {
        CamScrApplyLimits();
    }
}

void CamScrStart(s32 arg0) {
    camScrState = 1;
    gCamScrStartId = arg0;
}

void CamScrSetTable(s32 arg0) {
    camScrTable = arg0;
}

u8 *CamScrTableEntry(s32 index) {
    s32 *base = (*(s32 * *) &camScrTable);
    s32 *table = base + base[0];
    s32 *p = table + 1;

    if (p[0] < index) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    {
        s32 *e = &p[index];
        return (u8 *) base + e[1];
    }
}

void *CamScrGet(s32 arg0) {
    CamScrTable *t = (*(CamScrTable * *) &camScrTable);

    CamScrTable *q = (CamScrTable *)((u8 *)t + arg0 - arg0);

    if (t == ((void *)0)) {
        return ((void *)0);
    }
    if (arg0 >= t->count) {
        return ((void *)0);
    }
    if (arg0 < 0) {
        return ((void *)0);
    }
    return (u8 *)t + q->offs[arg0];
}

void CamScrUpdate(void) {
    switch (camScrState) {
    case 0:
        EvtSystemFlagSet(0x18, 0, 0);
        EvtSystemFlagSet(0x18, 1, 0);
        return;
    case 2:
        EvtSystemFlagSet(0x18, 1, 0);
        camScrState = CamScrExec(camScrState, (u8 *)&camField, 0);
        break;
    case 1:
        EvtSystemFlagSet(0x18, 0, 1);
        EvtSystemFlagSet(0x18, 1, 0);
        {
            void *script = CamScrGet(gCamScrStartId);

            camScrState = CamScrExec(camScrState, (u8 *)&camField, script);
        }
        break;
    case 3:
        if (ScriptFlagTestBit(0x18, 1, 0) != 0) {
            camScrState = 2;
            camScrState = CamScrExec(2, (u8 *)&camField, 0);
        }
        break;
    case 4:
        camScrState = 0;
        return;
    }
    switch (camScrState) {
    case 0:
        EvtSystemFlagSet(0x18, 0, 0);
        return;
    case 2:
        EvtSystemFlagSet(0x18, 1, 0);
        return;
    case 3:
        EvtSystemFlagSet(0x18, 1, 1);
        return;
    case 4:
        camScrState = 0;
        break;
    }
}

s32 CamScrStateGet(void) {
    return camScrState;
}

void CamScrApplyLimits(void) {
    f32 angle;
    S214050 *limits;

    if (camField.flags & 1) {
        return;
    }
    angle = camField.yaw * 360.0 / 65536.0;
    limits = ((S214050 * (*)(void)) FldCamConfigGet)();
    switch (((s32 (*)(void)) FieldCamGetZoomMode)()) {
    case 0:
    case 2:
    case 3:
        break;
    case 1:
        angle = limits->angle;
        break;
    case 4:
        angle = CamScrClampYaw(angle);
        break;
    }
    if (limits->flags & 0x10) {
        angle = CamScrClampYaw(angle);
    }
    if (camScrState == 0) {
        camField.yaw = angle * 65536.0 / 360.0;
    }
}

f32 CamScrClampYaw(f32 angle) {
    S2140502 *lim = ((S2140502 * (*)(void)) FldCamConfigGet)();

    if (lim->min > lim->max) {
        if (0.0f <= angle) {
            if (angle < lim->min) {
                angle = lim->min;
            }
        } else if (lim->max < angle) {
            angle = lim->max;
        }
    } else {
        if (angle < lim->min) {
            angle = lim->min;
        } else if (lim->max < angle) {
            angle = lim->max;
        }
    }
    if (angle < 0.0f) {
        angle += 360.0;
    }
    return angle;
}

f32 CamEdgeFade(void) {
    s32 mode;
    S2140503 *limits;
    f32 angle;
    f32 edge;
    f32 over;

    mode = ((s32 (*)(void)) FieldCamGetZoomMode)();
    limits = ((S2140503 * (*)(void)) FldCamConfigGet)();
    angle = CamGet()->yaw * 360.0 / 65536.0;
    edge = 1.0f;
    if (mode != 4 && !(limits->flags & 0x10)) {
        return edge;
    }
    if (gFieldPad->buttonsPressed > gFieldPad->buttons) {
        if (limits->max < limits->min && angle >= 0.0f) {
            angle -= 360.0f;
        }
        if (angle < limits->max) {
            over = limits->max - angle;
            if (over < 20.0f) {
                edge = over / 20.0f;
            }
        }
    } else {
        if (limits->max < limits->min && angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle > limits->min) {
            over = angle - limits->min;
            if (over < 20.0f) {
                edge = over / 20.0f;
            }
        }
    }
    return edge;
}
