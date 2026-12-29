/* The party on the map: its own light, vector and node helpers, then moving, ladders and member models. */
#include "common.h"
#include "field_pad.h"
#include "field_camera.h"
#include "field_save.h"
#include "field_movecmd.h"
#include "field_parts.h"
#include "field_light.h"
#include "field_vec.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "field_gph.h"
#include "field_party.h"
#include "field_trail.h"
#include "field_pad.h"

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

/* this function's view of a new member and its model: as FieldActor and
 * FieldActorModel, but the three words it clears last are pointers here, and
 * only that orders the stores as on the disc */
typedef struct {
    u8 unk0[0x2];
    u16 kind;
    s32 status;
    u8 unk8[0x2A];
    u16 flags;
    u8 unk34[0x20];
    f32 unk54;
    f32 unk58;
    s32 unk5C;
    f32 unk60;
} NewMemberModel;

typedef struct {
    s16 unk0;
    u16 kind;
    s8 state;
    u8 unk5;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 unkB[0x5];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    void *unk20;
    NewMemberModel *model;
    void *unk28;
    void *unk2C;
} NewMember;

typedef struct {
    s32 refs;
    FieldActorModel *model;
    s32 motion;
    u8 matrix[1];
    u8 unkD[0x3];
} PartTex;

typedef struct {
    u8 unk0[0x8];
    s32 loaded;
    u8 unkC[0xC];
    s32 data;
} PartyModelWork;

/* the polygon a figure stands on, as far as the party reads it */
typedef struct {
    s16 type;
    u8 unk2[0x5];
    u8 flags;
    u8 unk8[0x18];
    f32 move[3];
} MapFloor;

void MtxPushMatrix(s32 matrix);
extern Motion *ChrModelGetMotion(Animated *, s16);
extern s32 D_00238A6C;
extern s32 gPartyFootstepSound;
extern PartyState gParty;
extern s16 gPartyCount;
extern PartyState *gPartyStatePtr;
extern FieldActor *PartyGetMemberById(s32 id);
extern s32 FldPointLightFindById(s32 kind);
extern FieldLight *FldPointLightAdd(s32 kind);
extern void FldPointLightAttachPart(FieldLight *node, FieldActorModel *model, s32 arg2);
extern s32 ScriptFlagTestBit(s32 index, s32 bit, s32 value);
extern void ChrMotUpdate(void *model);
extern u8 gDebugDispFlags;
extern s32 gPartyBlinkMask;
extern u8 gFieldPartyExtraModelPools[];
extern u8 gFieldInvViewMatrix[];
extern f32 gPartyAttachOffset[4];
extern s32 gPartyMotionNodePos[];
extern s32 ScriptFlagsGet(s32 arg0, s32 arg1);
extern s32 ChrModelGetPartByIndex(FieldActorModel *model, s32 arg1);
extern PartTex *PartTexFind(s32 motion);
extern PartTex *PartTexFindFree(void);
extern void ChrModelDraw(FieldActorModel *model);
extern void ShadowDrawModelOnGround(FieldActorModel *model, s32 arg1, f32 arg2);
extern s32 MtxLoad(void *matrix);
extern void ChrModelGetPartXform(FieldActorModel *model, s32 arg1, s32 frame, f32 *out, f32 time);
extern void MdlPoolSelect(u8 *arg0);
extern s32 MdlPoolResetData(void);
extern s32 TexListCreate(s32 data);
extern f32 gPartyLeaderPosition[3];
extern s32 gEvtAreaStepSoundPriority;
extern s32 gEvtAreaStepSound;
extern void SndPlayAt(s32 handle, s32 sound, f32 *pos);
extern s32 gMapSphereHitMask;
extern u8 mapPolyHitFlags;
extern void CamTiltModeSet(void);
extern MapFloor *MapSphereMove(f32 *pos, f32 *vel, f32 radius);
extern void AreaTriggerUpdate(FieldActor *o);
extern s32 gFieldRunMode;
extern s32 gFieldInputLock;
extern s8 gDebugEnabled;
extern s32 gPartyMoveFlags;
extern s8 gFieldCollisionMode;
extern void MtxSinCos(s32 angle, f32 *a, f32 *b);
extern NJS_VECTOR chrLadderWork[];
extern s32 gChrLadderAngle;
extern void FldInputLockSet(s32 arg0, s32 arg1);
extern f32 gChrLadderMotionPos[];
extern s8 gLadderDownStartFrames[];
extern s8 gLadderUpStartFrames[];
extern s32 gLadderDirection;
extern ChrTrail *D_00239884;
extern f32 gMemberPartPosition[];
extern void FldObjMoveToDirect(FieldActor *m, void *to, s32 flags, f32 time);
extern void FldObjMoveVelocityDirect(FieldActor *m, void *to, s32 flags, f32 time);
extern void FldMoveCmdGlobalAdd31(NJS_VECTOR *position, f32 time);
extern f32 ChrModelMotionLastFrame(FieldActorModel *model, s32 motion);
extern s32 ChrMotIsEnd(FieldActorModel *model);
extern f32 fldMoveJumpVelX;
extern f32 fldMoveJumpVelY;
extern f32 fldMoveJumpVelZ;

void PartyPadMove(FieldPad *pad, FieldCamera *cam);
void PartyMemberUpdateModel(FieldActor *m, s32 order);
void PartyLeaderPhysics(FieldActor *o);
void PartyMemberPhysics(FieldActor *o);
void PartyGuestPhysics(FieldActor *o);
s32 FldDirXZToAngle(f32 x, f32 z);
void FldObjMoveCmdUpdate(FieldActor *o, FldMoveCmd *c);
void PartyMoveCmdRemove(FieldActor *o, FldMoveCmd *n);

void LightSetColorParty(FieldLight *light, f32 x, f32 y, f32 z) {
    light->color[0] = x;
    light->color[1] = y;
    light->color[2] = z;
}

/* empty */
void func_001CA250(void) {
}

void LightSetDirectionParty(FieldLight *light, f32 *v) {
    light->direction[0] = *v++;
    light->direction[1] = v[0];
    light->direction[2] = v[1];
}

void LightGetDirectionParty(FieldLight *light, f32 *out) {
    *out++ = light->direction[0];
    out[0] = light->direction[1];
    out[1] = light->direction[2];
}

void LightSetDirectionXYZParty(FieldLight *light, f32 x, f32 y, f32 z) {
    light->direction[0] = x;
    light->direction[1] = y;
    light->direction[2] = z;
}

/* Writes all three to the same place. */
void LightGetDirectionXYZParty(FieldLight *light, f32 *out) {
    *out = light->direction[0];
    *out = light->direction[1];
    *out = light->direction[2];
}

void LightSetIntensityParty(FieldLight *light, f32 x, f32 y) {
    light->intensity[0] = x;
    light->intensity[1] = y;
}

void LightGetIntensityParty(FieldLight *light, f32 *x, f32 *y) {
    *x = light->intensity[0];
    *y = light->intensity[1];
}

void LightSetSpotAnglesParty(FieldLight *light, f32 x, f32 y) {
    light->spotAngle[0] = x;
    light->spotAngle[1] = y;
}

void LightSetRangeParty(FieldLight *light, f32 x, f32 y) {
    light->range[0] = x;
    light->range[1] = y;
}

void LightSetPositionParty(FieldLight *light, f32 *v) {
    light->pos[0] = *v++;
    light->pos[1] = v[0];
    light->pos[2] = v[1];
}

void LightGetPositionParty(FieldLight *light, f32 *pos) {
    *pos++ = light->pos[0];
    pos[0] = light->pos[1];
    pos[1] = light->pos[2];
}

void LightSetPositionXYZParty(FieldLight *light, f32 x, f32 y, f32 z) {
    light->pos[0] = x;
    light->pos[1] = y;
    light->pos[2] = z;
}

void LightGetPositionXYZParty(FieldLight *light, f32 *x, f32 *y, f32 *z) {
    *x = light->pos[0];
    *y = light->pos[1];
    *z = light->pos[2];
}

void LightOnParty(FieldLight *light) {
    light->flags |= 1;
}

void LightOffParty(FieldLight *light) {
    light->flags &= ~1;
}

/* the bytes a light command of this type takes */
s32 PartyLightTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirPartyModel(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirPartyModel(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirPartyModel(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirPartyModel(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirPartyModel(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirPartyModel(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointPartyModel(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointPartyModel(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWPartyModel(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScalePartyModel(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidPartyModel(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddPartyModel(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubPartyModel(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulPartyModel(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3PartyModel(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyPartyModel(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterPartyModel(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizePartyModel(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossPartyModel(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotPartyModel(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisPartyModel(f32 *in, f32 *out) {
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

void ObjMoveToParty(FieldMover *m, f32 *pos) {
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

void ObjMoveToXYZParty(FieldMover *m, f32 x, f32 y, f32 z) {
    m->moved.x = x - m->pos.x;
    m->moved.y = y - m->pos.y;
    m->moved.z = z - m->pos.z;
    m->pos.x = x;
    m->pos.y = y;
    m->pos.z = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationParty(FieldObj *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

/* The same from three values. */
void ObjSetRotationXYZParty(FieldObj *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleParty(FieldObj *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleParty(FieldObj *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZParty(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionParty(FieldObj *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZParty(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationParty(FieldObj *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZParty(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleParty(FieldObj *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleParty(FieldObj *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZParty(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateParty(FieldObj *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZParty(FieldObj *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitParty(FieldObj *object, f32 *center, f32 *degrees) {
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

void ObjScaleByParty(FieldObj *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZParty(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ObjSetAlphaPartyModel(FieldObj2 *object, s8 alpha) {
    object->alpha = alpha;
}

void ObjGetAlphaPartyModel(FieldObj2 *object, s32 *alpha) {
    *alpha = object->alpha;
}

void ObjSetPositionPartyModel(FieldObj2 *object, f32 *pos) {
    object->pos[0] = pos[0];
    object->pos[1] = pos[1];
    object->pos[2] = pos[2];
}

void ObjSetPositionXYZPartyModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationPartyModel(FieldObj2 *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

/* The same from three values. */
void ObjSetRotationXYZPartyModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAnglePartyModel(FieldObj2 *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScalePartyModel(FieldObj2 *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZPartyModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionPartyModel(FieldObj2 *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZPartyModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationPartyModel(FieldObj2 *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZPartyModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAnglePartyModel(FieldObj2 *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScalePartyModel(FieldObj2 *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZPartyModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslatePartyModel(FieldObj2 *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZPartyModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitPartyModel(FieldObj2 *object, f32 *center, f32 *degrees) {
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

void ObjScaleByPartyModel(FieldObj2 *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZPartyModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ObjSetMotionPartyModel(FieldObj2 *object, s16 motion, f32 frame) {
    object->motion = motion;
    object->frame = frame;
}

void ObjSetMotionNumberPartyModel(FieldObj2 *object, s16 motion) {
    object->motion = motion;
}

f32 ObjGetMotionFramePartyModel(FieldObj2 *object) {
    return object->frame;
}

void ObjSetMotionFramePartyModel(FieldObj2 *object, f32 frame) {
    object->frame = frame;
}

/* holds the motion on its last frame */
void ObjMotionHoldEndPartyModel(FieldObj2 *object) {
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

f32 ObjMotionLastFramePartyModel(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ObjSetPartyModelFlags(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->flags |= flags;
        return;
    }
    object->flags &= ~flags;
}

void ObjSetMotionFlagsPartyModel(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->motion |= flags;
        return;
    }
    object->motion &= ~flags;
}

/* sets the switch at D_00238A6C */
void func_001CBB18(void) {
    D_00238A6C = 1;
}

/* clears the switch at D_00238A6C */
void func_001CBB28(void) {
    D_00238A6C = 0;
}

/* footstep sounds are numbered from 1000 */
void PartyFootstepSetSound(s32 arg0) {
    gPartyFootstepSound = arg0 + 0x3E8;
}

/* the walking party's state */
PartyState *PartyGetState(void) {
    return &gParty;
}

/* how many are walking */
s16 PartyGetCount(void) {
    return gPartyCount;
}

/* puts a member at a fixed height, turned from a heading, on motion 4 */
void func_001CBB68(FieldActor *actor, s32 heading, s32 turn) {
    FieldActorModel *model = actor->model;

    model->ang[1] = heading + turn;
    model->pos[1] = 30.0f;
    if (actor->attr != 4) {
        actor->attr = 4;
        actor->vector[1] = 30.0f;
    }
}

/* set a member and its model to the standing state */
void PartyMemberInit(NewMember *o, NewMemberModel *model) {
    o->state = 1;
    o->unk5 = 0;
    o->unkA = 0;
    o->unk14 = 0;
    o->unk18 = 0;
    o->unk1C = 0;
    o->unk10 = 0;
    model->unk54 = 0;
    o->model = model;
    o->unk6 = 0;
    o->unk20 = 0;
    o->unk2C = 0;
    o->unk28 = 0;
    model->unk5C = 0;
    o->unk0 = 0x14;
    o->unk8 = 0x48F;
    model->unk60 = model->unk58 = 90.0f;
    ObjSetMotionPartyModel(model, 1, model->unk54);
    model->flags = (model->flags & 0xFFE7) | 0x400;
    o->kind = model->kind;
    o->model->status &= ~2;
    o->model->status &= ~1;
}

static inline void Release(FldMoveCmd *node) {
    while (node != 0) {
        FldMoveCmd *next = node->next;

        FldMoveCmdFree(node);
        node = next;
    }
}

/* everyone stops, drops their move commands and starts to fall */
void PartyStopMoves(void) {
    s32 n = PartyGetCount();
    s32 i;

    for (i = 0; i < n; i++) {
        FieldActor *o = PartyMemberGet(i);
        FldMoveCmd *node;

        if (o == 0) {
            break;
        }
        node = o->moves;
        o->vector[0] = 0;
        o->vector[1] = -20.0f;
        o->vector[2] = 0;
        o->onTarget = 0;
        if (node != 0) {
            o->moves = 0;
            Release(node);
        }
    }
}

/* set the walkers back for a new area */
void PartyModelsSetup(void) {
    FieldActor *o;
    FieldActorModel *m;
    s32 i;
    s32 found;
    FieldLight *node;

    gPartyStatePtr = PartyGetState();
    gPartyStatePtr->flags = 0;
    for (i = 1; i < 10; i++) {
        o = PartyGetMemberById(i);
        if (o != 0) {
            m = o->model;
            o->status = 0;
            o->status2 = 0;
            o->df = 0;
            o->mode = 0;
            o->attr = 0x48F;
            do {
                o->unkE = 0;
            } while (0);
            m->frame = 0;
            m->motion = 1;
        }
    }
    o = PartyMemberGet(0);
    o->attr |= 0x800;
    o = PartyGetMemberById(8);
    m = o->model;
    m->motion = 1;
    m->frame = 0;
    if (m->texList != 0) {
        (*(void (**)(s32))njReleaseTextureSlot)(m->texList);
        m->texList = 0;
    }
    found = FldPointLightFindById(0xFF);
    node = (FieldLight *)found;
    if (found == 0) {
        node = FldPointLightAdd(0xFF);
        FldPointLightAttachPart(node, m, 1);
        LightSetRangeParty(node, 100.0f, 500.0f);
        LightSetPositionXYZParty(node, 0.0f, 0.0f, 0.0f);
        LightSetIntensityParty(node, 1.0f, 0.0f);
    }
    if (ScriptFlagTestBit(0x19, 2, 1) != 0) {
        o->attr |= 1;
        node->flags |= 1;
    } else {
        o->attr &= 0xFFFE;
    }
    o = PartyGetMemberById(9);
    m = o->model;
    o->attr &= 0xFBFA;
    m->motion = 1;
    m->frame = 0;
}

/* the per-frame motion update of the members and the two guests */
void PartyCalcPass(PartyState *list) {
    s32 n = list->count;
    s32 i;

    for (i = 0; i < n; i++) {
        FieldActor *o = PartyMemberGet(i);
        if (o == 0) {
            break;
        }
        ChrMotUpdate(o->model);
    }
    ChrMotUpdate(PartyGetMemberById(9)->model);
    ChrMotUpdate(PartyGetMemberById(8)->model);
}

/* draws the members and shadows, and the two guests beside the leader */
void PartyDrawPass(PartyState *args) {
    s32 count = args->count;
    PartTex *share;
    FieldActor *lead;
    FieldActor *o;
    s32 motion;
    s32 has;
    s32 loaded;
    s32 i;
    f32 *v;
    FieldActorModel *m;
    s32 frame;
    s32 height;
    f32 time;
    PartyModelWork *work;
    if (!(gDebugDispFlags & 1)) {
        return;
    }
    has = ScriptFlagsGet(0x19, 6);
    share = 0;
    lead = PartyMemberGet(0);
    motion = ChrModelGetPartByIndex(lead->model, 2);
    if (has != 0) {
        share = PartTexFind(motion);
        if (share == 0) {
            share = PartTexFindFree();
            share->model = lead->model;
            share->motion = motion;
            share->refs++;
        }
    }
    loaded = ScriptFlagTestBit(0x19, 0, 1) != 0;
    for (i = 0; i < count; i++) {
        o = PartyMemberGet(i);
        if (o == 0) {
            continue;
        }
        if (loaded) {
            o->attr |= 0x1000;
        }
        if (!(o->attr & 1)) {
            continue;
        }
        if (o->attr & 0x1000) {
            if (!((gPartyBlinkMask >> i) & 1)) {
                gPartyBlinkMask |= 1 << i;
                continue;
            }
            gPartyBlinkMask &= ~(1 << i);
        }
        ChrModelDraw(o->model);
        if (o->attr & 8) {
            FieldActor *t;
            njControl3D(0x2400);
            t = PartyMemberGet(0);
            {
                s32 f = *(s16 *)&t->attr;

                ShadowDrawModelOnGround(o->model, (f & 0x800) && (o->attr & 4) ? 0 : 1, 40.0f);
            }
            njControl3D(0);
        }
    }
    o = PartyGetMemberById(9);
    if (o->attr & 1) {
        m = o->model;
        m->attr &= 0xFF7F;
        if (ScriptFlagTestBit(0x19, 1, 1) != 0) {
            ((void (*)(void)) (*((s32 *) 0x10087C)))();
            MtxLoad(gFieldInvViewMatrix);
            ((void (*)(s32, void *)) (*((s32 *) 0x1007E8)))(0, share->matrix);
            v = gPartyAttachOffset;
            *(v++) = -36.601f;
            *(v++) = 33.399f;
            *v = -9.122f;
            v -= 2;
            v[3] = 1.0f;
            MtxTransformFull((FieldVec4 *)v, (FieldVec4 *)v);
            if (!(o->attr & 0x40)) {
                m->motion = 1;
            }
            VecCopyDirPartyModel(m->pos, v);
            frame = lead->model->motion;
            time = lead->model->frame;
            ChrModelGetPartXform(lead->model, 0, frame, gPartyMotionNodePos, time);
            height = gPartyMotionNodePos[4];
            ChrModelGetPartXform(lead->model, 1, frame, gPartyMotionNodePos, time);
            m->ang[1] = lead->model->ang[1] + (height + gPartyMotionNodePos[4]);
            ((s32 (*)(void)) (*((s32 *) 0x10080C)))();
        }
        ChrModelDraw(m);
    }
    o = PartyGetMemberById(8);
    if (o->attr & 1) {
        if (o->model->texList == 0) {
            MdlPoolSelect(gFieldPartyExtraModelPools);
            MdlPoolResetData();
            work = o->model->work;
            work->loaded = TexListCreate(work->data);
            o->model->texList = work->loaded;
        }
        if (ScriptFlagTestBit(0x19, 2, 1) != 0) {
            ((void (*)(void)) (*((s32 *) 0x10087C)))();
            MtxLoad(share->matrix);
            if (!(o->attr & 0x40)) {
                o->model->motion = 5;
            }
            ChrModelDraw(o->model);
            ((void (*)(void)) (*((s32 *) 0x10080C)))();
        } else {
            ChrModelDraw(o->model);
        }
    }
}

/* the distance over the ground from a point of the trail to pos */
f32 PartyDistXZ(ChrTrail *trail, s32 back, f32 *pos) {
    TrailPoint *p = ChrTrailGet(trail, back);
    f32 dx = p->pos.x - pos[0];
    f32 dz = p->pos.z - pos[2];
    f32 d = dx * dx + dz * dz;

    if (d < 0.01f) {
        return 0.0f;
    }
    return sqrtf(d);
}

/* Walks the party for a frame. The leader goes where the pad says and leaves a
 * trail, and the others follow it at a distance, each `spacing` behind the one before. */
void PartyUpdate(PartyState *party) {
    s32 count;
    s32 state;
    s32 moving = 0;
    FieldActor *m;
    TrailPoint *p;
    ChrTrail *trail;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 px;
    f32 py;
    f32 pz;
    f32 gap;
    f32 spacing;
    f32 dist;
    f32 move;
    s32 i;
    s32 order;
    s32 place;

    gPartyStatePtr = PartyGetState();
    count = PartyGetCount();
    m = PartyMemberGet(0);
    do {
        if (m == 0 || !(m->attr & 2)) {
            break;
        }
        switch (m->mode) {
        case 0:
        case 3:
        case 4:
            PartyPadMove(gFieldPad, &camField);
            break;
        case 2:
            PartyMemberUpdateModel(m, 0);
            break;
        }
        PartyLeaderPhysics(m);
        if (m->model->motion == 4) {
            state = 4;
            party->flags |= 3;
        }
        p = ChrTrailGet(gPartyStatePtr->trail, 0);
        dx = p->pos.x - m->model->pos[0];
        dy = p->pos.y - m->model->pos[1];
        dz = p->pos.z - m->model->pos[2];
        dist = sqrtf(dx * dx + dz * dz);
        if ((gPartyStatePtr->flags & 1) || m->speed >= 0.1f) {
            ChrTrailPush(gPartyStatePtr->trail, m->model->pos, m->model->motion);
            moving = 1;
        }
    } while (0);

    order = 1;
    if (m->speed >= 20.0f) {
        spacing = gap = 150.0f;
    } else {
        spacing = gap = 100.0f;
    }
    for (i = 1; i < count; i++) {
        m = PartyMemberGet(i);
        if (m == 0 || !(m->attr & 2)) {
            continue;
        }
        switch (m->mode) {
        case 0:
        case 3:
        case 4:
            if (gPartyStatePtr->flags & 1) {
                place = m->df;
                p = ChrTrailGet(gPartyStatePtr->trail, place);
                dx = p->pos.x - m->model->pos[0];
                dy = p->pos.y - m->model->pos[1];
                dz = p->pos.z - m->model->pos[2];
            } else {
                place = m->df;
                place += moving;
                trail = gPartyStatePtr->trail;
                dist = ChrTrailSumDist(trail, 0, place);
                dist += PartyDistXZ(trail, place, m->model->pos);
                dist -= gap;
                do {
                    move = m->speed;
                    if (dist <= 0.0f) {
                        move *= 0.5f;
                        if (move < 0.1f) {
                            move = 0.0f;
                        }
                        dz = dx = dy = 0.0f;
                        break;
                    }
                    if (dist < move) {
                        move = dist;
                        break;
                    }
                    if (__builtin_fabsf(dist - move) < 10.0f) {
                        move = dist;
                        break;
                    }
                    move += 10.0f;
                } while (0);
                do {
                    if (dist <= 0.0f) {
                        break;
                    }
                    p = ChrTrailGet(gPartyStatePtr->trail, place);
                    px = p->pos.x;
                    py = p->pos.y;
                    pz = p->pos.z;
                    dx = px - m->model->pos[0];
                    dy = py - m->model->pos[1];
                    dz = pz - m->model->pos[2];
                    dist = sqrtf(dx * dx + dz * dz);
                    if (dist < 0.1f) {
                        if (--place == 0) {
                            break;
                        }
                        p = ChrTrailGet(gPartyStatePtr->trail, place);
                        px = p->pos.x;
                        py = p->pos.y;
                        pz = p->pos.z;
                        dx = px - m->model->pos[0];
                        dy = py - m->model->pos[1];
                        dz = pz - m->model->pos[2];
                        dist = sqrtf(dx * dx + dz * dz);
                    }
                    if (dist <= move) {
                        move -= dist;
                        if (--place != 0) {
                            do {
                                p = ChrTrailGet(gPartyStatePtr->trail, place);
                                dx = p->pos.x - px;
                                dy = p->pos.y - py;
                                dz = p->pos.z - pz;
                                dist = sqrtf(dx * dx + dz * dz);
                                if (move < dist) {
                                    break;
                                }
                                px = p->pos.x;
                                move -= dist;
                                py = p->pos.y;
                                pz = p->pos.z;
                            } while (--place != 0);
                        }
                        if (dist < 0.01f) {
                            dz = dx = dy = 0.0f;
                            if (!moving) {
                                place--;
                            }
                        } else {
                            dist = move / dist;
                            dx *= dist;
                            dy *= dist;
                            dz *= dist;
                            px += dx;
                            py += dy;
                            pz += dz;
                            dx = px - m->model->pos[0];
                            dy = py - m->model->pos[1];
                            dz = pz - m->model->pos[2];
                        }
                    } else if (dist < 0.01f) {
                        dz = dx = dy = 0.0f;
                        if (!moving) {
                            place--;
                        }
                    } else {
                        dist = move / dist;
                        dx *= dist;
                        dy *= dist;
                        dz *= dist;
                    }
                } while (0);
                gap += spacing;
                if (place < 0) {
                    place = 0;
                }
            }
            if (place >= 0x80) {
                place = 0x7F;
            }
            if (p->floor == 4) {
                state = 4;
            }
            m->df = place;
            m->vector[0] = dx;
            m->vector[1] = dy;
            m->vector[2] = dz;
            break;
        case 2:
            PartyMemberUpdateModel(m, order);
            break;
        }
        order++;
        PartyMemberPhysics(m);
    }
    if ((party->flags & 2) && state != 4) {
        party->flags &= ~3;
    }
    PartyGuestPhysics(PartyGetMemberById(9));
}

/* where the leader is */
f32 *PartyLeaderGetPosition(void) {
    FieldActorModel *m = PartyMemberGet(0)->model;

    gPartyLeaderPosition[0] = m->pos[0];
    gPartyLeaderPosition[1] = m->pos[1];
    gPartyLeaderPosition[2] = m->pos[2];
    return gPartyLeaderPosition;
}

/* put the party and the leader's trail at one place */
void PartySetPositionAll(f32 *pos) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];
    s32 i;
    ChrTrail *trail;

    for (i = 0; i < 4; i++) {
        FieldActor *o = PartyMemberGet(i);
        FieldActorModel *m;

        if (o == 0) {
            break;
        }
        m = o->model;
        if (m == 0) {
            break;
        }
        m->pos[0] = x;
        m->pos[1] = y;
        m->pos[2] = z;
    }
    trail = gParty.trail;
    for (i = 0; i <= trail->count; i++) {
        TrailPoint *p = &trail->points[i];

        p->pos.x = x;
        p->pos.y = y;
        p->pos.z = z;
    }
    trail->head = 0;
}

/* stand, walk or run by the speed */
void PartyMemberSelectMotion(FieldActor *o, f32 speed) {
    FieldActorModel *m;
    if (o->attr & 0x40) {
        return;
    }
    if (o->status == 4) {
        if (o->onTarget != 0) {
            o->status = 1;
        }
        return;
    }
    goto start;
walk:
    if (speed < 11.99f) {
        o->status = 2;
        ObjSetMotionNumberPartyModel(m, 2);
        NO_TAIL_CALL();
    } else {
        o->status = 3;
        ObjSetMotionNumberPartyModel(m, 3);
        NO_TAIL_CALL();
    }
    return;
start:
    m = o->model;
    m->attr |= 0xC00;
    if (!(speed < 0.1f)) {
        goto walk;
    }
    o->status = 1;
    ObjSetMotionNumberPartyModel(m, 1);
    NO_TAIL_CALL();
}

/* the sound of a footstep */
void PartyMemberStepSound(FieldActor *o) {
    s32 limit;
    s8 step;
    f32 speed;
    if (!(o->attr & 1)) {
        return;
    }
    speed = o->speed;
    step = o->unkE;
    if (!(speed < 0.1f)) {
        limit = 0xC;
        if (speed < 11.99f) {
            limit = 0x10;
        }
        if (o->mode == 2) {
            limit = 0xC;
        }
        if (limit < step) {
            s32 sound;
            s32 handle;
            if (o->onTarget == 0) {
                return;
            }
            if (gEvtAreaStepSoundPriority == 0) {
                sound = gPartyFootstepSound;
            } else {
                sound = gEvtAreaStepSound + 0x3E8;
            }
            handle = SndAlloc(sound);
            if (handle >= 0) {
                SndPlayAt(handle, sound, o->model->pos);
            }
            step = 0;
        }
        step++;
        o->unkE = step;
    }
}

/* turn the model the way the member is going */
void PartyMemberFaceVelocity(FieldActor *o) {
    if (o->attr & 0x80) {
        f32 x = o->vector[0];
        f32 z = o->vector[2];

        if (sqrtf(x * x + z * z) > 0.5f) {
            s32 a = FldDirXZToAngle(x, z);
            FieldActorModel *m;
            s32 v;
            s32 turned;

            m = o->model;
            do {
                turned = a - 0x8000;
            } while (0);
            o->direction = a;
            v = turned & 0xFFFF;
            m->ang[1] = v;
            return;
        }
    }
    o->model->ang[1] = (o->direction - 0x8000) & 0xFFFF;
}

/* one frame of a figure the player walks: the floor's push, gravity, collision and the move.
   The empty loops stand for checks compiled out of the game; the code differs without them. */
void PartyLeaderPhysics(FieldActor *o) {
    f32 len;
    f32 x;
    f32 y;
    f32 z;
    f32 speed;
    u32 touch;
    FieldActorModel *model;
    MapFloor *floor;
    model = o->model;
    speed = o->speed;
    if (speed > 11.99f) {
        CamTiltModeSet();
    }
    if (o->moves != 0) {
        FldObjMoveCmdUpdate(o, o->moves);
    }
    floor = o->onTarget;
    do {
        if (((floor != 0) && (floor->type == 0x10)) && (floor->flags & 1)) {
            do {
            } while (0);
            model->pos[0] += floor->move[0];
            model->pos[1] += floor->move[1];
            model->pos[2] += floor->move[2];
        }
    } while (0);
    do {
    } while (0);
    if (o->attr & 4) {
        if ((floor == 0) || (!(speed < 0.01f))) {
            if (floor != 0) {
                o->vector[1] -= 8.166667f;
            } else {
                o->vector[1] -= 16.333334f;
            }
            if (o->vector[1] < (-200.0f)) {
                o->vector[1] = -200.0f;
            }
        }
    }
    x = o->vector[0];
    y = o->vector[1];
    z = o->vector[2];
    len = sqrtf(((x * x) + (y * y)) + (z * z));
    do {
    } while (0);
    o->status2 = 0;
    if (!(len < 0.01f)) {
        f32 *pos = o->model->pos;
        touch = (o->attr >> 10) & 3;
        if (touch & 2) {
            touch |= 4;
        }
        if (touch != 0) {
            gMapSphereHitMask = touch;
            o->onTarget = MapSphereMove(pos, &o->vector[0], 40.0f);
            o->status2 = mapPolyHitFlags;
        }
    }
    AreaTriggerUpdate(o);
    x = o->vector[0];
    y = o->vector[1];
    z = o->vector[2];
    len = sqrtf(((x * x) + (y * y)) + (z * z));
    if (0.1f <= len) {
        o->speed = len;
        o->model->pos[0] += o->vector[0];
        o->model->pos[1] += o->vector[1];
        o->model->pos[2] += o->vector[2];
    } else {
        o->speed = 0;
        o->vector[0] = 0;
        o->vector[1] = 0;
        o->vector[2] = 0;
    }
    o->direction = o->direction & 0xFFFF;
    if (o->direction & 0x8000) {
        o->direction -= 0x10000;
    }
    len = sqrtf((x * x) + (z * z));
    PartyMemberSelectMotion(o, len);
    PartyMemberStepSound((FieldActor *)o);
    PartyMemberFaceVelocity((FieldActor *)o);
    ObjMotionHoldEndPartyModel(o->model);
    if ((o->onTarget != 0) && (o->moves == 0)) {
        if (len > 0.5f) {
            o->vector[0] *= 0.5f;
            o->vector[2] *= 0.5f;
        } else {
            o->vector[0] = 0;
            o->vector[2] = 0;
        }
    }
}

/* a follower's step against the map */
void PartyMemberPhysics(FieldActor *o) {
    f32 x;
    f32 y;
    f32 z;
    f32 len;
    u32 touch;
    FieldActorModel *m;
    if (o->moves != 0) {
        FldObjMoveCmdUpdate(o, o->moves);
    }
    if (o->mode == 1) {
        MapFloor *floor = o->onTarget;
        do {
            if ((floor != 0) && (floor->type == 0x10)) {
                m = o->model;
                m->pos[0] += floor->move[0];
                m->pos[1] += floor->move[1];
                m->pos[2] += floor->move[2];
            }
        }
        while (0);
    }
    x = o->vector[0];
    y = o->vector[1];
    z = o->vector[2];
    len = sqrtf(((x * x) + (y * y)) + (z * z));
    o->status2 = 0;
    if (o->mode == 1) {
        if (o->attr & 4) {
            if ((o->onTarget != 0) && (len < 0.01f)) {
                o->vector[1] = 0;
            } else {
                if (o->vector[1] == 0.0f) {
                    *(volatile f32 *)&o->vector[1] = o->vector[1] - 8.166667f;
                } else {
                    *(volatile f32 *)&o->vector[1] = o->vector[1] - 16.333334f;
                }
                if (o->vector[1] < (-200.0f)) {
                    o->vector[1] = -200.0f;
                }
            }
        }
        x = o->vector[0];
        y = o->vector[1];
        z = o->vector[2];
        len = sqrtf(((x * x) + (y * y)) + (z * z));
        if (!(len < 0.01f)) {
            touch = (o->attr >> 10) & 3;
            if (touch & 2) {
                touch |= 4;
            }
            if (touch != 0) {
                gMapSphereHitMask = touch;
                o->onTarget = MapSphereMove(o->model->pos, &o->vector[0], 40.0f);
                o->status2 = mapPolyHitFlags;
            }
        }
    }
    x = o->vector[0];
    y = o->vector[1];
    z = o->vector[2];
    o->model->pos[0] += o->vector[0];
    o->model->pos[1] += o->vector[1];
    o->model->pos[2] += o->vector[2];
    o->speed = sqrtf(((x * x) + (y * y)) + (z * z));
    len = sqrtf((x * x) + (z * z));
    PartyMemberSelectMotion(o, len);
    PartyMemberFaceVelocity(o);
    ObjMotionHoldEndPartyModel(o->model);
    if (o->mode == 1) {
        PartyMemberStepSound(o);
    }
    if ((o->onTarget != 0) && (o->moves == 0)) {
        if (len > 0.5f) {
            o->vector[0] *= 0.5f;
            o->vector[2] *= 0.5f;
        } else {
            o->vector[0] = 0;
            o->vector[2] = 0;
        }
    }
}

/* a guest's step against the map */
void PartyGuestPhysics(FieldActor *o) {
    f32 x;
    f32 y;
    f32 z;
    f32 len;
    u32 touch;
    FieldActorModel *m;
    if (o->moves != 0) {
        FldObjMoveCmdUpdate(o, o->moves);
    }
    x = o->vector[0];
    y = o->vector[1];
    z = o->vector[2];
    len = sqrtf(((x * x) + (y * y)) + (z * z));
    do {
    }
    while (0);
    if (o->onTarget == 0) {
        if (o->attr & 4) {
            o->vector[1] -= 16.333334f;
            if (o->vector[1] < (-200.0f)) {
                o->vector[1] = -200.0f;
            }
        }
    }
    o->status2 = 0;
    if (o->attr & 2) {
        do {
        }
        while (0);
        if (!(len < 0.1f)) {
            touch = (o->attr >> 10) & 3;
            if (touch & 2) {
                touch |= 4;
            }
            if (touch != 0) {
                gMapSphereHitMask = touch;
                o->onTarget = MapSphereMove(o->model->pos, &o->vector[0], 40.0f);
                o->status2 = mapPolyHitFlags;
            }
        }
    }
    m = o->model;
    m->pos[0] += o->vector[0];
    m->pos[1] += o->vector[1];
    m->pos[2] += o->vector[2];
    if (o->mode != 2) {
        PartyMemberSelectMotion(o, len);
        sqrtf((x * x) + (z * z));
        PartyMemberFaceVelocity(o);
        ObjMotionHoldEndPartyModel(o->model);
    } else {
        m->ang[1] = (o->direction - 0x8000) & 0xFFFF;
    }
}

/* turns the pad into the leader's velocity and heading */
void PartyPadMove(FieldPad *pad, FieldCamera *cam) {
    f32 v[2];
    s32 still = 1;
    s32 run = 0;
    f32 x;
    f32 y;
    f32 speed;
    f32 mag;
    f32 dx;
    f32 dz;
    s32 heading;
    FieldActor *o;

    run = (pad->held & 2) != 0 ? still : 0;
    run ^= gSaveData->options & 1;
    x = 0.0f;
    y = 0.0f;
    speed = 0.0f;
    if (pad->held & 0x40) {
        x = -1.0f;
    }
    if (pad->held & 0x80) {
        x = 1.0f;
    }
    if (pad->held & 0x10) {
        y = -1.0f;
    }
    if (pad->held & 0x20) {
        y = 1.0f;
    }
    mag = __builtin_fabsf(x) + __builtin_fabsf(y);
    if (0.0f < mag) {
        if (mag == 2.0f) {
            x *= 0.7072f;
            y *= 0.7072f;
        }
        speed = 10.0f;
        still = 0;
        if (run) {
            speed = 30.0f;
        }
    }
    if (*(u32 *)&pad->unk1C != 0) { /* both axes of the stick at once */
        still = 0;
        x = pad->unk1C;
        y = pad->turn;
        speed = sqrtf(x * x + y * y);
        if (0.1f < speed) {
            x /= speed;
            y /= speed;
        } else {
            x = y = 0.0f;
        }
        if (speed < 10.0f) {
            speed = 0.0f;
            still = 1;
        } else {
            switch (gFieldRunMode) {
            case 0:
                if (110.0f <= speed) {
                    speed = 30.0f;
                } else {
                    speed = 10.0f;
                }
                break;
            case 1:
                if (run) {
                    speed = 30.0f;
                } else {
                    speed = 10.0f;
                }
                break;
            case 2:
                speed = speed * 30.0f * 0.0078125f;
                break;
            }
        }
    }
    o = PartyMemberGet(0);
    if (gParty.unk0 == 1) {
        still = 1;
    }
    if (o->status == 4) {
        still = 1;
    }
    if (PartyMemberGet(0)->onTarget == 0) {
        still = 1;
    }
    if (gFieldInputLock & 1) {
        still = 1;
    }
    if (still == 0) {
        if (gDebugEnabled == 1 && (pad->held & 6) == 6) {
            speed = 100.0f;
        }
        if (!(gPartyMoveFlags & 2) && 10.0f < speed) {
            speed = 10.0f;
        }
        if (speed <= 0.1f) {
            speed = 0.0f;
        }
        MtxSinCos(cam->yaw, &v[0], &v[1]);
        dx = x * v[1] + y * v[0];
        dz = -x * v[0] + y * v[1];
        dz *= speed;
        dx *= speed;
        if (1.0f < y) {
            y = 1.0f;
        }
        if (y < -1.0f) {
            y = -1.0f;
        }
        if (0.0f < x) {
            heading = (s32)(acosf(y) * 65536.0 / 6.283184) + 0x8000;
        } else {
            heading = acosf(-y) * 65536.0 / 6.283184;
        }
        o->speed = speed;
        o->vector[0] = dx;
        o->direction = heading + cam->yaw;
        o->vector[2] = dz;
    } else {
        if (gFieldCollisionMode != 0) {
            return;
        }
        o->vector[2] = 0.0f;
        o->speed = 0.0f;
        o->vector[0] = 0.0f;
    }
    o->vector[1] = 0.0f;
}

/* start a climb between two points */
void ChrLadderStart(NJS_VECTOR *ends, f32 angle) {
    FieldActor *lead = PartyMemberGet(0);
    float new_var;
    FieldActorModel *m;
    s32 i;
    s32 step;
    f32 h;
    f32 top;
    double a;
    double b;
    if (lead->mode == 2) {
        return;
    }
    if (ends[0].y > ends[1].y) {
        m = lead->model;
        chrLadderWork[0].x = ends[1].x;
        chrLadderWork[0].y = ends[1].y;
        chrLadderWork[0].z = ends[1].z;
        chrLadderWork[1].x = ends[0].x;
        chrLadderWork[1].y = ends[0].y;
        chrLadderWork[1].z = ends[0].z;
    } else {
        m = lead->model;
        for (i = 0; i < 2; i++) {
            chrLadderWork[i].x = ends[i].x;
            chrLadderWork[i].y = ends[i].y;
            chrLadderWork[i].z = ends[i].z;
        }
    }
    gChrLadderAngle = (angle * 65536.0) / 360.0;
    h = m->pos[1];
    new_var = chrLadderWork[0].y - h;
    top = chrLadderWork[1].y;
    a = new_var;
    if (a < 0) {
        a = 0 - a;
    }
    b = top - h;
    if (b < 0) {
        b = 0 - b;
    }
    step = 40;
    if (!(a >= b)) {
        step = 30;
    }
    for (i = 0; i < 4; i++) {
        lead = PartyMemberGet(i);
        if (lead != 0) {
            lead->timer = i * step;
  do { } while (0);
            lead->mode = 2;
            lead->status = 0;
        }
    }
    FldInputLockSet(0, 1);
}

/* how far the root part moves between a frame of one motion and a frame of another,
 * turned by the ladder's heading */
void ChrLadderMotionDelta(FieldActorModel *model, s32 from, f32 fromFrame, f32 toFrame, s32 to, f32 *out) {
    f32 *p = gChrLadderMotionPos;
    f32 angle = gChrLadderAngle * 6.283184 * 0.0000152587890625;
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;

    ChrModelGetPartXform(model, 1, from, p, fromFrame);
    x = p[0];
    y = p[1];
    z = p[2];
    ChrModelGetPartXform(model, 1, to, p, toFrame);
    dx = p[0] - x;
    dz = p[2] - z;
    dy = p[1] - y;
    out[1] = dy;
    out[0] = -(dx * c + dz * s);
    out[2] = -(-dx * s + dz * c);
}

/* a member of the party climbs between the two ends of a ladder */
void PartyMemberUpdateModel(FieldActor *m, s32 order) {
    NJS_VECTOR at;
    FieldActorModel *model;
    void *to;
    f32 *p;
    f32 angle;
    f32 s;
    f32 c;
    f32 d;
    f32 y;
    f32 low;
    f32 top;
    f32 z;
    double toTop;
    double toLow;
    s32 which;
    s32 flags;

    switch (m->status) {
    case 0:
        m->vector[0] = 0.0f;
        m->vector[1] = 0.0f;
        m->vector[2] = 0.0f;
        flags = m->attr;
        flags |= 0x40;
        flags &= ~0xC04;
        m->attr = flags;
        ObjSetMotionNumberPartyModel(m->model, 1);
        y = m->model->pos[1];
        top = chrLadderWork[0].y;
        low = chrLadderWork[1].y;
        d = top - y;
        toTop = d;
        if (toTop < 0) {
            toTop = -toTop;
        }
        d = low - y;
        toLow = d;
        if (toLow < 0) {
            toLow = -toLow;
        }
        if (toTop < toLow) {
            gLadderDirection = 1;
        } else {
            gLadderDirection = 0;
        }
        m->status++;
        break;
    case 1:
        if (m->timer != 0) {
            m->timer--;
        } else {
            m->timer = 0;
            m->status++;
        }
        break;
    case 2:
        if (m->timer == 0) {
            angle = gChrLadderAngle * 6.283184 * 0.0000152587890625;
            s = -sinf(angle);
            c = -cosf(angle);
            if (gLadderDirection == 0) {
                ChrModelGetPartXform(m->model, 1, 8, gMemberPartPosition, 0.0f);
                which = 1;
                z = gMemberPartPosition[2];
                angle = z - 40.0f;
            } else {
                angle = -40.0f;
                which = 0;
            }
            p = &chrLadderWork[which].x;
            at.x = *p++ + angle * s;
            at.y = *p++;
            at.z = *p + angle * c;
            ObjSetMotionNumberPartyModel(m->model, 2);
            FldObjMoveToDirect(m, &at, 0, 10.0f);
        }
        if (m->moves == 0) {
            m->timer = 0;
            m->status++;
            m->vector[0] = 0.0f;
            m->vector[1] = 0.0f;
            m->vector[2] = 0.0f;
        } else {
            m->timer++;
        }
        break;
    case 3:
        m->attr &= ~0x80;
        m->direction = gChrLadderAngle;
        m->timer = 0;
        m->status++;
    case 4:
        model = m->model;
        if (m->timer == 0) {
            if (gLadderDirection == 0) {
                ObjSetMotionNumberPartyModel(model, 8);
                model->frame = 0.0f;
                ChrLadderMotionDelta(model, 1, model->frame, model->frame, 8, (f32 *)&at);
                model->pos[0] -= at.x;
                model->pos[1] -= at.y;
                model->pos[2] -= at.z;
                if (order == 0) {
                    at.x = model->pos[0];
                    at.y = model->pos[1] + 180.0f;
                    at.z = model->pos[2];
                    CamLockSet(0, 1);
                    FldMoveCmdGlobalAdd31(&at, 5.0f);
                }
            } else {
                ObjSetMotionNumberPartyModel(model, 5);
                model->frame = 0.0f;
            }
            model->attr &= ~0x800;
        }
        if (ChrMotIsEnd(model)) {
            if (order == 0) {
                CamLockSet(0, 0);
            }
            m->timer = 0;
            m->status++;
        } else {
            m->timer++;
        }
        break;
    case 5:
        if (m->timer == 0) {
            m->unkE = 10;
            if (gLadderDirection == 0) {
                ObjSetMotionPartyModel(m->model, 9, gLadderUpStartFrames[m->chrNo]);
            } else {
                ObjSetMotionPartyModel(m->model, 6, gLadderDownStartFrames[m->chrNo]);
            }
            m->model->attr |= 0x800;
        }
        y = m->model->pos[1];
        top = chrLadderWork[0].y;
        low = chrLadderWork[1].y;
        if (gLadderDirection == 0) {
            if (y == top) {
                m->status++;
                m->vector[1] = 0.0f;
                m->timer = 0;
                m->model->pos[1] = top;
                break;
            }
            d = top - y;
            if (d < -10.0f) {
                d = -10.0f;
            }
            m->vector[1] = d;
            m->speed = -d;
        } else {
            model = m->model;
            ChrLadderMotionDelta(model, 1, 0.0f, ChrModelMotionLastFrame(model, 7), 7, (f32 *)&at);
            top = low - at.y;
            if (y >= top) {
                m->status++;
                m->vector[1] = 0.0f;
                m->timer = 0;
                if (order == 0) {
                    at.x += model->pos[0];
                    at.y += model->pos[1] + 180.0f;
                    at.z += model->pos[2];
                    CamLockSet(0, 1);
                    FldMoveCmdGlobalAdd31(&at, 5.0f);
                }
                break;
            }
            d = top - y;
            if (d > 10.0f) {
                d = 10.0f;
            }
            m->vector[1] = d;
            m->speed = d;
        }
        m->timer++;
        break;
    case 6:
        m->model->attr &= ~0x800;
        if (m->timer == 0) {
            if (gLadderDirection == 0) {
                ObjSetMotionPartyModel(m->model, 10, 0.0f);
            } else {
                ObjSetMotionPartyModel(m->model, 7, 0.0f);
            }
        }
        if (ChrMotIsEnd(m->model)) {
            m->timer = 0;
            m->status++;
        } else {
            m->timer++;
        }
        break;
    case 7:
        model = m->model;
        if (m->timer == 0) {
            if (gLadderDirection == 0) {
                m->direction += 0x8000;
                angle = m->direction * 6.283184 * 0.0000152587890625;
            } else {
                ChrLadderMotionDelta(model, 1, 0.0f, model->frame, 7, (f32 *)&at);
                model->pos[0] += at.x;
                model->pos[1] += at.y;
                model->pos[2] += at.z;
                CamLockSet(0, 0);
                angle = gChrLadderAngle * 6.283184 * 0.0000152587890625;
            }
            s = sinf(angle);
            c = cosf(angle);
            ObjSetMotionPartyModel(m->model, 2, 0.0f);
            m->model->attr |= 0x800;
            if (order == 0) {
                m->attr |= 0x484;
                at.x = -s * 10.0f;
                at.y = 0.0f;
                z = -c * 10.0f;
                at.z = z;
                FldObjMoveVelocityDirect(m, &at, 0, 20.0f);
            } else {
                m->attr |= 0x484;
                to = ChrTrailGet(D_00239884, order * 5);
                ObjSetMotionPartyModel(m->model, 2, 0.0f);
                FldObjMoveToDirect(m, to, 0, 10.0f);
            }
            m->onTarget = 0;
            m->timer++;
        } else {
            if (m->timer == 8 && order == 0) {
                m->attr |= 0x800;
            }
            if (m->moves == 0) {
                if (order == 0) {
                    m->attr |= 0x800;
                }
                CamGet();
                m->vector[0] = 0.0f;
                m->vector[1] = 0.0f;
                m->vector[2] = 0.0f;
                flags = m->attr;
                flags &= ~0x40;
                m->attr = flags;
                m->mode = 0;
                m->timer = 0;
                m->status = 0;
                m->df = 0;
                if (order == PartyGetCount() - 1) {
                    FldInputLockSet(0, 0);
                }
            } else {
                m->timer++;
            }
        }
        break;
    }
    ObjMotionHoldEndPartyModel(m->model);
}

/* one frame of a figure's move command: hop or walk to a point, then settle there */
void FldObjMoveCmdUpdate(FieldActor *o, FldMoveCmd *c) {
    f32 d[4];
    f32 speed;
    f32 len;
    f32 dist;
    f32 near;
    f32 s;
    f32 inv;
    f32 far;
    f32 *to;
    if (c != 0)
        for (;;) {
            switch (c->type) {
            case 2:
                if (c->flags & 0x10) {
                    if (!(o->attr & 4)) {
                        c->state = 3;
                    } else if (c->state == 0) {
                        c->state++;
                        to = c->u.move.pos;
                        speed = c->u.move.speed;
                        VecSubPartyModel(d, to, o->model->pos);
                        d[1] = 0.0f;
                        d[3] = 0.0f;
                        len = VuVecDot(d, d);
                        near = sqrtf(len);
                        if (near < 1.0f) {
                            c->state = 3;
                        }
                        inv = near / speed;
                        s = InvSqrt(len) * speed;
                        if (1.0f <= inv) {
                            fldMoveJumpVelX = d[0] * s;
                            fldMoveJumpVelY = (inv * 8.166667f) + ((to[1] - o->model->pos[1]) / inv);
                            fldMoveJumpVelZ = d[2] * s;
                        } else {
                            fldMoveJumpVelX = d[0];
                            fldMoveJumpVelY = 0.0f;
                            fldMoveJumpVelZ = d[2];
                        }
                        o->speed = speed;
                        o->vector[0] = fldMoveJumpVelX;
                        o->vector[1] = fldMoveJumpVelY;
                        o->vector[2] = fldMoveJumpVelZ;
                        o->status = 4;
                        if (!(c->flags & 0x20)) {
                            o->direction = FldDirXZToAngle(fldMoveJumpVelX, fldMoveJumpVelZ);
                        }
                        gPartyStatePtr->flags |= 3;
                    } else if (c->state == 2) {
                        if ((o->timer++) < 30) {
                            o->timer++;
                        } else {
                            gPartyStatePtr->flags &= 0xFC;
                            c->state = 3;
                        }
                    } else if (o->onTarget != 0) {
                        o->speed = 0.0f;
                        o->status = 1;
                        o->vector[0] = 0.0f;
                        o->vector[1] = 0.0f;
                        o->vector[2] = 0.0f;
                        o->timer = 0;
                        if (!(c->flags & 0x20)) {
                            o->direction = FldDirXZToAngle(fldMoveJumpVelX, fldMoveJumpVelZ);
                        }
                        c->state = 2;
                    }
                } else if (c->state == 2) {
                    o->attr |= 0x80;
                    o->vector[0] = 0.0f;
                    o->vector[1] = 0.0f;
                    o->vector[2] = 0.0f;
                    o->speed = 0.0f;
                    c->state = 3;
                } else {
                    if (c->state == 0) {
                        c->state++;
                    }
                    speed = c->u.move.speed;
                    VecSubPartyModel(d, c->u.move.pos, o->model->pos);
                    d[3] = 0.0f;
                    far = VuVecDot(d, d);
                    inv = InvSqrt(far);
                    dist = sqrtf(far);
                    if (speed < dist) {
                        s = inv * speed;
                        o->speed = speed;
                        o->vector[0] = d[0] * s;
                        o->vector[1] = d[1] * s;
                        o->vector[2] = d[2] * s;
                        if (((o->attr & 4) && (__builtin_fabsf(d[0]) < 0.5f)) &&
                            (__builtin_fabsf(d[2]) < 0.5f)) {
                            o->speed = dist;
                            o->vector[0] = 0.0f;
                            o->vector[1] = 0.0f;
                            o->vector[2] = 0.0f;
                            c->state = 2;
                        } else if (c->flags & 0x20) {
                            o->attr &= 0xFF7F;
                        }
                    } else {
                        o->speed = dist;
                        o->vector[0] = d[0];
                        if (o->attr & 4) {
                            o->vector[1] = 0.0f;
                        } else {
                            o->vector[1] = d[1];
                        }
                        o->vector[2] = d[2];
                        c->state = 2;
                    }
                }
                break;
            case 3:
                to = c->u.move.pos;
                {
                    f32 left = c->u.move.speed;

                    if (c->flags & 0x20) {
                        o->attr &= 0xFF7F;
                    }
                    if (left <= 0.0f) {
                        o->speed = o->vector[2] = o->vector[1] = o->vector[0] = 0.0f;
                        o->attr |= 0x80;
                        c->state = 3;
                    } else {
                        o->speed = sqrtf(VecDotPartyModel(d, d));
                        o->vector[0] = c->u.move.pos[0];
                        o->vector[1] = to[1];
                        o->vector[2] = to[2];
                        c->u.move.speed -= 1.0f;
                    }
                }
                break;
            }
            if (c->state == 3) {
                PartyMoveCmdRemove(o, c);
                c = c->next;
                if (c == 0) {
                    break;
                }
                continue;
            }
            c = c->next;
            if (c == 0) {
                break;
            }
            if (!(c->flags & 1)) {
                break;
            }
        }
}

/* the heading (0x10000 a turn) of a direction on the ground */
s32 FldDirXZToAngle(f32 x, f32 z) {
    f32 n = InvSqrt(x * x + z * z);

    z *= n;
    x *= n;
    if (z > 1.0f) {
        z = 1.0f;
    }
    if (z < -1.0f) {
        z = -1.0f;
    }
    if (x > 0.0f) {
        return -(s32)(acosf(-z) * 65536.0 / 6.283184);
    }
    return acosf(-z) * 65536.0 / 6.283184;
}

/* unlink a move command from a member and free it */
void PartyMoveCmdRemove(FieldActor *o, FldMoveCmd *n) {
    FldMoveCmd *cur;
    FldMoveCmd *prev;

    if (o->moves == n) {
        o->moves = n->next;
        FldMoveCmdFree(n);
        return;
    }
    prev = 0;
    cur = o->moves;
    goto loop;
found:
    prev->next = cur->next;
    ((s32 (*)(FldMoveCmd *))FldMoveCmdFree)(cur);
    return;
loop:
    if (cur == 0) return;
    if (cur == n) goto found;
    prev = cur;
    cur = cur->next;
    goto loop;
}

/* code's low bit sets or clears, the rest is which flag */
void PartyMoveFlagWrite(s32 code) {
    s32 bit = 1 << (code >> 1);

    if ((1 & code) == 1) {
        gPartyMoveFlags |= bit;
        return;
    }
    gPartyMoveFlags &= ~bit;
}

/* the i'th walking member, or 0 */
FieldActor *PartyMemberGet(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= gParty.count) {
        return 0;
    }
    return gParty.members[i];
}
