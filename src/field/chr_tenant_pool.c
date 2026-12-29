/* Tenants as a set: their pools, lights, updates, drawing and frame lists. */
#include "common.h"
#include "field_parts.h"
#include "field_vec.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "field_gph.h"
#include "field_tenant.h"
#include "field_party.h"
#include "field_movecmd.h"
#include "field_trail.h"
#include "field_light.h"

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

/* the polygon a tenant stands on, as far as its step reads it */
typedef struct {
    s16 type;
    u8 unk2[0x5];
    u8 flags;
    u8 unk8[0x18];
    f32 move[3];
} MapFloor;

void MtxPushMatrix(s32 matrix);
extern Motion *ChrModelGetMotion(Animated *, s16);
extern s32 gFieldMapModelPool;
extern void MdlPoolSelect(void *pool);
extern u8 *MdlPoolLayout(u8 *start, u8 *end, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 FldMemAlloc(s32 size);
extern ChrTenantModelSetList *fldModelTable;
extern s32 MdlPoolReset(void);
extern void MapModelFreeTextures(void);
extern void MdlPoolClear(void);
extern s32 MdlPoolAddModel(s32 arg0, s32 arg1);
extern s32 MdlPoolGetModel(s32 index);
extern u8 gDebugDispFlags;
extern u8 gModelColorOverride;
extern s32 ScriptFlagsGet(s32 a, s32 b);
extern void ChrModelDraw(FieldActorModel *model);
extern void ShadowDrawModelOnGround(FieldActorModel *model, u32 flag, f32 alpha);
extern s32 gMapSphereHitMask;
extern s32 mapPolyHitFlags;
extern MapFloor *MapSphereMove(f32 *pos, f32 *vel, f32 radius);
extern s32 FldDirXZToAngle(f32 x, f32 z);
extern void ChrTenantAiUpdateSpecial(TenantChr *o, void *script);
extern void ChrTenantAiUpdate(TenantChr *o, void *script);
extern void ChrMotUpdate(FieldActorModel *model);
extern s32 FldPointLightFindById(s32 kind);
extern FieldLight *FldPointLightAdd(s32 kind);
extern void FldPointLightAttachPart(FieldLight *node, s32 arg1, s32 arg2);
extern void FldMoveCmdGlobalAdd41(FieldActorModel *model, f32 x, f32 y, s32 arg1, s32 arg2);
extern s32 FldMoveCmdGlobalAdd42(FieldActorModel *model, f32 x, f32 y, s32 arg1, s32 arg2);
extern u8 *FieldMapGetData(void);
/* a tenant as the map describes it; only its number is read here */
typedef struct {
    s16 no;
    u8 unk2[0x76];
} TenantDesc;

extern void ChrTenantSetup(TenantChr *c, TenantDesc *desc, s32 count);

void ChrTenantMoveCmdRemove(TenantChr *o, FldMoveCmd *n);
void ChrTenantUpdateChain(TenantChr *o);
TenantChr *ChrTenantFindById(s32 id);

void LightSetColorTenant(FieldLight *light, f32 x, f32 y, f32 z) {
    light->color[0] = x;
    light->color[1] = y;
    light->color[2] = z;
}

/* empty */
void func_001D2300(void) {
}

void LightSetDirectionTenant(FieldLight *light, f32 *v) {
    light->direction[0] = *v++;
    light->direction[1] = v[0];
    light->direction[2] = v[1];
}

void LightGetDirectionTenant(FieldLight *light, f32 *out) {
    *out++ = light->direction[0];
    out[0] = light->direction[1];
    out[1] = light->direction[2];
}

void LightSetDirectionXYZTenant(FieldLight *light, f32 x, f32 y, f32 z) {
    light->direction[0] = x;
    light->direction[1] = y;
    light->direction[2] = z;
}

/* Writes all three to the same place. */
void LightGetDirectionXYZTenant(FieldLight *light, f32 *out) {
    *out = light->direction[0];
    *out = light->direction[1];
    *out = light->direction[2];
}

void LightSetIntensityTenant(FieldLight *light, f32 x, f32 y) {
    light->intensity[0] = x;
    light->intensity[1] = y;
}

void LightGetIntensityTenant(FieldLight *light, f32 *x, f32 *y) {
    *x = light->intensity[0];
    *y = light->intensity[1];
}

void LightSetSpotAnglesTenant(FieldLight *light, f32 x, f32 y) {
    light->spotAngle[0] = x;
    light->spotAngle[1] = y;
}

void LightSetRangeTenant(FieldLight *light, f32 x, f32 y) {
    light->range[0] = x;
    light->range[1] = y;
}

void LightSetPositionTenant(FieldLight *light, f32 *v) {
    light->pos[0] = *v++;
    light->pos[1] = v[0];
    light->pos[2] = v[1];
}

void LightGetPositionTenant(FieldLight *light, f32 *pos) {
    *pos++ = light->pos[0];
    pos[0] = light->pos[1];
    pos[1] = light->pos[2];
}

void LightSetPositionXYZTenant(FieldLight *light, f32 x, f32 y, f32 z) {
    light->pos[0] = x;
    light->pos[1] = y;
    light->pos[2] = z;
}

void LightGetPositionXYZTenant(FieldLight *light, f32 *x, f32 *y, f32 *z) {
    *x = light->pos[0];
    *y = light->pos[1];
    *z = light->pos[2];
}

void LightOnTenant(FieldLight *light) {
    light->flags |= 1;
}

void LightOffTenant(FieldLight *light) {
    light->flags &= ~1;
}

/* the bytes a tenant command of this type takes */
s32 TenantTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirTenant(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirTenant(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirTenant(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirTenant(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirTenant(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirTenant(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointTenant(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointTenant(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWTenant(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleTenant(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidTenant(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddTenant(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubTenant(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulTenant(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Tenant(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyTenant(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterTenant(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeTenant(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossTenant(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotTenant(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisTenant(f32 *in, f32 *out) {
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

void ObjMoveToTenant(FieldMover *m, f32 *pos) {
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

void ObjMoveToXYZTenant(FieldMover *m, f32 x, f32 y, f32 z) {
    m->moved.x = x - m->pos.x;
    m->moved.y = y - m->pos.y;
    m->moved.z = z - m->pos.z;
    m->pos.x = x;
    m->pos.y = y;
    m->pos.z = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationTenant(FieldObj *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

/* The same from three values. */
void ObjSetRotationXYZTenant(FieldObj *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleTenant(FieldObj *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleTenant(FieldObj *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZTenant(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionTenant(FieldObj *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZTenant(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationTenant(FieldObj *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZTenant(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleTenant(FieldObj *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleTenant(FieldObj *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZTenant(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateTenant(FieldObj *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZTenant(FieldObj *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitTenant(FieldObj *object, f32 *center, f32 *degrees) {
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

void ObjScaleByTenant(FieldObj *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZTenant(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ObjSetAlphaTenantModel(FieldObj2 *object, s8 alpha) {
    object->alpha = alpha;
}

void ObjGetAlphaTenantModel(FieldObj2 *object, s32 *alpha) {
    *alpha = object->alpha;
}

void ObjSetPositionTenantModel(FieldObj2 *object, f32 *pos) {
    object->pos[0] = pos[0];
    object->pos[1] = pos[1];
    object->pos[2] = pos[2];
}

void ObjSetPositionXYZTenantModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationTenantModel(FieldObj2 *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

/* The same from three values. */
void ObjSetRotationXYZTenantModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleTenantModel(FieldObj2 *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleTenantModel(FieldObj2 *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZTenantModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionTenantModel(FieldObj2 *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZTenantModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationTenantModel(FieldObj2 *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZTenantModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleTenantModel(FieldObj2 *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleTenantModel(FieldObj2 *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZTenantModel(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateTenantModel(FieldObj2 *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZTenantModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitTenantModel(FieldObj2 *object, f32 *center, f32 *degrees) {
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

void ObjScaleByTenantModel(FieldObj2 *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZTenantModel(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ObjSetMotionTenantModel(FieldObj2 *object, s16 motion, f32 frame) {
    object->motion = motion;
    object->frame = frame;
}

void ObjSetMotionNumberTenantModel(FieldObj2 *object, s16 motion) {
    object->motion = motion;
}

f32 ObjGetMotionFrameTenantModel(FieldObj2 *object) {
    return object->frame;
}

void ObjSetMotionFrameTenantModel(FieldObj2 *object, f32 frame) {
    object->frame = frame;
}

/* holds the motion on its last frame */
void ObjMotionHoldEndTenantModel(FieldObj2 *object) {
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

f32 ObjMotionLastFrameTenantModel(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ObjSetFlagsTenantModel(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->flags |= flags;
        return;
    }
    object->flags &= ~flags;
}

void ObjSetMotionFlagsTenantModel(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->motion |= flags;
        return;
    }
    object->motion &= ~flags;
}

/* lays the tenant list, the model sets, the model pool and the trail pool out
 * from mem, and gives the first byte after them */
u8 *FrameListsInit(u8 *mem) {
    u8 *area;
    s32 *pool;

    chrTenants = (ChrTenantList *)mem;
    mem += 0x800;
    gChrTenantModelSets = (ChrTenantModelSetList *)mem;
    chrTenants->count = 0;
    chrTenants->chr = 0;
    gChrTenantModelSets->count = 0;
    mem += 0x1000;
    MdlPoolSelect(&gFieldMapModelPool);
    pool = &gFieldMapModelPool;
    pool[0] = 0x10;
    pool[1] = 0x20;
    pool[2] = 0x500;
    pool[3] = 0x3E8;
    pool[4] = 0x140;
    pool[5] = 0x30;
    area = MdlPoolLayout(mem, mem + 0x1C000, 0x20, 0x500, 0x3E8, 0x140);
    gChrTrailPool.base = area;
    gChrTrailPool.next = area;
    gChrTrailPool.end = mem = area + 0x17B00;
    return mem;
}

/* room for count tenants */
void ChrTenantAlloc(s32 count) {
    chrTenants->count = count;
    if (count != 0) {
        TenantChr *chr = (TenantChr *)FldMemAlloc(count * sizeof(TenantChr));

        if (chr != 0) {
            chrTenants->chr = chr;
            return;
        }
        chrTenants->count = 0;
        chrTenants->chr = 0;
    }
}

/* forget the tenants' models and trails */
void ChrTenantPoolReset(void) {
    MdlPoolSelect(&gFieldMapModelPool);
    MdlPoolReset();
    gChrTrailPool.next = gChrTrailPool.base;
    gChrTenantModelSets->count = 0;
}

/* the same, and the map's models and frame lists with them */
void FrameListsReset(void) {
    MdlPoolSelect(&gFieldMapModelPool);
    MapModelFreeTextures();
    MdlPoolClear();
    fldModelTable->count = 0;
    gChrTrailPool.next = gChrTrailPool.base;
    gChrTenantModelSets->count = 0;
}

/* the next trail from the pool */
u32 ChrTrailPoolAlloc(void) {
    u32 p = gChrTrailPool.next;
    u32 next = p + 0x1778;

    if (next >= gChrTrailPool.end) {
        return 0;
    }
    gChrTrailPool.next = next;
    return p;
}

/* hand the trails out again from the start */
void ChrTrailPoolReset(void) {
    gChrTrailPool.next = gChrTrailPool.base;
}

/* says how many tenants there are */
s32 ChrTenantSetCount(s32 count) {
    chrTenants->count = count;
    return 1;
}

/* how many tenants there are */
s32 ChrTenantGetCount(void) {
    return chrTenants->count;
}

/* how many tenants there are, a second copy */
s32 ChrTenantCountGet(void) {
    return chrTenants->count;
}

/* adds a model to the tenants' pool */
s32 ChrTenantMdlPoolAddModel(s32 arg0, s32 arg1) {
    MdlPoolSelect(&gFieldMapModelPool);
    return MdlPoolAddModel(arg0, arg1);
}

/* a model of the tenants' pool */
s32 ChrTenantPoolGetModel(s32 index) {
    MdlPoolSelect(&gFieldMapModelPool);
    return MdlPoolGetModel(index);
}

/* draw the objects' models, blinking every other frame */
void ChrTenantDrawPass(void) {
    s32 frame;
    s32 i;
    s32 n;
    s32 j;
    TenantChr *objs;

    if (!(gDebugDispFlags & 2)) {
        return;
    }
    frame = ScriptFlagsGet(0x18, 0xC0) >> 6;
    n = chrTenants->count;
    objs = chrTenants->chr;
    for (i = 0; i < n; i++) {
        TenantChr *o = &objs[i];

        if (!(o->flags & 0x1000)) {
            continue;
        }
        if (!(o->flags & 1)) {
            continue;
        }
        if (o->flags & 0x10 ? frame & 2 : frame & 1) {
            continue;
        }
        if (!(o->flags & 0x10)) {
            if (o->model == 0) {
                continue;
            }
            ChrModelDraw(o->model);
            if (o->flags & 8) {
                njControl3D(0x2400);
                ShadowDrawModelOnGround(o->model, o->area == 0, o->radius);
                njControl3D(0);
            }
        } else if (o->record != 0) {
            for (j = 0; j < 4; j++) {
                if (((TenantLine *)o->record)->link[j].used != 0) {
                    FieldActorModel *model = ((TenantLine *)o->record)->link[j].model;

                    if (model != 0) {
                        ChrModelDraw(model);
                        if (o->flags & 8) {
                            njControl3D(0x2400);
                            ShadowDrawModelOnGround(model, o->area == 0, o->radius);
                            njControl3D(0);
                        }
                    }
                }
            }
        }
    }
    gModelColorOverride = 0;
}

/* walks a figure along the steps of a path */
void ChrTenantStepMove(TenantChr *o, FldMoveCmd *step) {
    f32 v[4];
    FieldActorModel *m;
    f32 *to;
    f32 speed;
    f32 len;
    f32 dist;
    f32 inv;
    f32 k;
    f32 left;

    if (step == 0) {
        return;
    }
    m = o->model;
    for (;;) {
        switch (step->type) {
        case 2:
            if (step->flags & 0x10) {
                f32 frames;
                f32 rise;

                to = step->u.move.pos;
                speed = step->u.move.speed;
                v[0] = to[0] - m->pos[0];
                v[1] = to[1] - m->pos[1];
                v[2] = to[2] - m->pos[2];
                v[3] = 0.0f;
                len = VuVecDot(v, v);
                frames = sqrtf(len) / speed;
                rise = frames * 8.166667f + (to[1] - o->model->pos[1]) / frames;
                k = InvSqrt(len) * speed;
                o->speed = speed;
                o->vel[0] = v[0] * k;
                o->vel[1] = rise;
                o->vel[2] = v[2] * k;
                ObjSetMotionTenantModel(o->model, 4, 0.0f);
                if (!(step->flags & 0x20)) {
                    v[1] = 0.0f;
                    (*(f32 (**)(f32 *))njUnitVectorSlot)(v);
                    if (v[0] > 0.0f) {
                        o->dir = (s32)(acosf(v[2]) * 65536.0 / 6.283184) + 0x8000;
                    } else {
                        o->dir = (s32)(acosf(-v[2]) * 65536.0 / 6.283184);
                    }
                }
                step->state = 3;
            } else if (step->state == 2) {
                o->flags |= 0x80;
                o->vel[0] = 0.0f;
                o->vel[1] = 0.0f;
                o->vel[2] = 0.0f;
                o->speed = 0.0f;
                step->state = 3;
            } else {
                to = step->u.move.pos;
                speed = step->u.move.speed;
                v[0] = to[0] - m->pos[0];
                v[1] = to[1] - m->pos[1];
                v[2] = to[2] - m->pos[2];
                v[3] = 0.0f;
                len = VuVecDot(v, v);
                inv = InvSqrt(len);
                dist = sqrtf(len);
                if (dist > speed) {
                    k = inv * speed;
                    o->speed = speed;
                    o->vel[0] = v[0] * k;
                    o->vel[1] = v[1] * k;
                    o->vel[2] = v[2] * k;
                    if ((o->flags & 4) && __builtin_fabsf(v[0]) < 0.5f && __builtin_fabsf(v[2]) < 0.5f) {
                        o->speed = dist;
                        o->vel[0] = 0.0f;
                        o->vel[1] = 0.0f;
                        o->vel[2] = 0.0f;
                        step->state = 2;
                    } else if (step->flags & 0x20) {
                        o->flags &= ~0x80;
                    }
                } else {
                    o->speed = dist;
                    o->vel[0] = v[0];
                    if (o->flags & 4) {
                        o->vel[1] = 0.0f;
                    } else {
                        o->vel[1] = v[1];
                    }
                    o->vel[2] = v[2];
                    step->state = 2;
                }
            }
            break;
        case 3:
            left = step->u.move.speed;
            to = step->u.move.pos;
            if (step->flags & 0x20) {
                o->flags &= ~0x80;
            }
            if (left <= 0.0f) {
                o->flags |= 0x80;
                o->vel[0] = 0.0f;
                o->vel[1] = 0.0f;
                o->vel[2] = 0.0f;
                o->speed = 0.0f;
                step->state = 3;
            } else {
                o->speed = sqrtf(VecDotTenant(v, v));
                o->vel[0] = to[0];
                o->vel[1] = to[1];
                o->vel[2] = to[2];
                step->u.move.speed -= 1.0f;
            }
            break;
        }
        if (step->state == 3) {
            ChrTenantMoveCmdRemove(o, step);
            step = step->next;
            if (step == 0) {
                break;
            }
        } else {
            step = step->next;
            if (step == 0 || !(step->flags & 1)) {
                return;
            }
        }
    }
}

/* moves a figure by its velocity, against the map, and turns it that way */
void ChrTenantMoveUpdate(TenantChr *o) {
    f32 next[4];
    FieldActorModel *m = o->model;
    f32 *vel;
    f32 *p;
    f32 x;
    f32 y;
    f32 z;
    f32 len;
    s32 n; /* the speed over the ground, then what the map is asked for */

    if (o->moves != 0) {
        ChrTenantStepMove(o, o->moves);
    }
    do {
        if (o->area == 0) {
            break;
        }
        if (((MapFloor *)o->area)->type != 0x10) {
            break;
        }
        if (!(((MapFloor *)o->area)->flags & 1)) {
            break;
        }
        o->model->pos[0] += ((MapFloor *)o->area)->move[0];
        o->model->pos[1] += ((MapFloor *)o->area)->move[1];
        o->model->pos[2] += ((MapFloor *)o->area)->move[2];
    } while (0);

    x = o->vel[0];
    vel = o->vel;
    z = o->vel[2];
    n = sqrtf(x * x + z * z);
    do {
        if (!(o->flags & 4)) {
            break;
        }
        if (o->area != 0 && n < 0.01f) {
            o->vel[1] = 0.0f;
            break;
        }
        if (o->vel[1] == 0.0f) {
            o->vel[1] -= 8.166667f;
        } else {
            o->vel[1] -= 16.333334f;
        }
        if (o->vel[1] < -200.0f) {
            o->vel[1] = -200.0f;
        }
    } while (0);

    p = vel;
    x = *p++;
    y = *p++;
    z = *p;
    len = sqrtf(x * x + y * y + z * z);
    while (!(len < 0.01f)) {
        n = (o->flags >> 10) & 3;
        if (!(o->flags & 0x10)) {
            if (n & 2) {
                n |= 4;
            }
        }
        if (n == 0) {
            break;
        }
        gMapSphereHitMask = n;
        o->area = MapSphereMove(m->pos, vel, o->radius);
        o->aiFlags = mapPolyHitFlags;
        if (mapPolyHitFlags & 4) {
            o->vel[0] = 0.0f;
            o->vel[1] = 0.0f;
            o->vel[2] = 0.0f;
        }
        break;
    }

    if (o->flags & 0x10) {
        ((TenantLine *)o->record)->flags &= 0xF;
        if (((TenantLine *)o->record)->trail != 0) {
            do {
                if (((TenantLine *)o->record)->flags & 8) {
                    break;
                }
                if (o->speed < 0.1f) {
                    goto noTrail;
                }
                if (o->state == 0x15) {
                    goto noTrail;
                }
            } while (0);
            do {
                ChrTrailPush(((TenantLine *)o->record)->trail, o->model->pos, o->model->motion);
                ((TenantLine *)o->record)->flags |= 0x10;
            } while (0);
            ChrTenantUpdateChain(o);
        }
    }
noTrail:
    x = vel[0];
    y = vel[1];
    z = vel[2];
    p = next;
    p[0] = o->model->pos[0] + x;
    p[1] = o->model->pos[1] + y;
    p[2] = o->model->pos[2] + z;
    o->model->pos[0] = p[0];
    o->model->pos[1] = p[1];
    o->model->pos[2] = p[2];
    o->speed = sqrtf(x * x + y * y + z * z);

    do {
        f32 pace;

        if (o->flags & 0x40) {
            break;
        }
        m->attr |= 0xC00;
        pace = sqrtf(x * x + z * z);
        if (o->flags2 & 2) {
            ObjSetMotionNumberTenantModel(m, 4);
            break;
        }
        if (pace < 0.01f) {
            ObjSetMotionNumberTenantModel(m, 1);
            break;
        }
        if (pace < 0.1f) {
            ObjSetMotionNumberTenantModel(m, 1);
            break;
        }
        if (pace < 11.99f) {
            ObjSetMotionNumberTenantModel(m, 2);
            break;
        }
        ObjSetMotionNumberTenantModel(m, 3);
    } while (0);

    do {
        f32 sq;
        f32 inv;

        if (!(o->flags & 0x80)) {
            break;
        }
        sq = x * x + z * z;
        if (sqrtf(sq) < 0.1f) {
            break;
        }
        inv = InvSqrt(sq);
        x *= inv;
        z *= inv;
        if (z > 1.0f) {
            z = 1.0f;
        }
        if (z < -1.0f) {
            z = -1.0f;
        }
        if (x > 0.0f) {
            o->dir = -(s32)(acosf(-z) * 65536.0 / 6.283184);
            break;
        }
        o->dir = (s32)(acosf(-z) * 65536.0 / 6.283184);
    } while (0);

    o->dir &= 0xFFFF;
    if (o->dir & 0x8000) {
        o->dir += 0xFFFF0000;
    }
    o->model->ang[1] = (o->dir - 0x8000) & 0xFFFF;
    ObjMotionHoldEndTenantModel(m);
    if (o->area != 0 && o->moves == 0) {
        if (sqrtf(x * x + z * z) > 0.5f) {
            o->vel[0] *= 0.5f;
            o->vel[2] *= 0.5f;
        } else {
            o->vel[0] = 0.0f;
            o->vel[2] = 0.0f;
        }
    }
}

/* move the followers of a line along its trail */
void ChrTenantUpdateChain(TenantChr *o) {
    TenantLine *line = o->record;
    s32 held;
    s32 spring;
    TenantLink *link = line->link;
    ChrTrail *trail = line->trail;
    s32 started = 0;
    s32 at = 0;
    f32 prevHalf;
    f32 half;
    s32 i;

    {
        s32 flags = line->flags;

        held = flags & 8;
        spring = flags & 0x10;
    }
    for (i = 0; i < 4; link++, i++) {
        FieldActorModel *m;
        s32 gap;

        if (link->used == 0) {
            continue;
        }
        m = link->model;
        if (!started) {
            ChrTrailGet(trail, at);
            started = 1;
            prevHalf = m->radius * 0.5f;
            if (prevHalf > 200.0f) {
                prevHalf = 200.0f;
            }
            continue;
        }
        ChrTrailGet(trail, at + link->gap);
        half = m->radius * 0.5f;
        if (half > 200.0f) {
            half = 200.0f;
        }
        if (!held) {
            if (m == 0) {
                at += 10;
                continue;
            }
            {
                s32 speed = link->speed;
                f32 d;
                f32 want;

                gap = link->gap;
                d = ChrTrailSumDist(trail, at, at + gap);
                want = prevHalf + half + 120.0f;
                ChrTrailSumDist(trail, at + gap - 1, at + gap);
                if (spring) {
                    if (d > want + 100.0f) {
                        speed = 1;
                    }
                    if (d < want - 100.0f) {
                        speed = 2;
                    }
                    if (__builtin_fabsf(d - want) < 30.0f) {
                        speed = 0;
                    }
                    if (speed == 1) {
                        gap--;
                    }
                    if (speed == 2) {
                        gap++;
                    }
                } else {
                    if (d > want + 100.0f) {
                        gap--;
                    }
                }
                link->speed = speed;
                if (gap < 0) {
                    gap = 0;
                }
                link->gap = gap;
            }
        } else {
            gap = link->gap;
        }
        at += gap;
        {
            TrailPoint *p = ChrTrailGet(trail, at);
            f32 dx = p->pos.x - m->pos[0];
            f32 dz = p->pos.z - m->pos[2];
            f32 dy;

            dy = p->pos.y - m->pos[1];
            m->motion = p->floor;
            if (sqrtf(dx * dx + dz * dz) >= 1.0f) {
                m->ang[1] = (FldDirXZToAngle(dx, dz) - 0x8000) & 0xFFFF;
                m->attr &= 0xFEFF;
            }
            m->pos[0] += dx;
            m->pos[1] += dy;
            m->pos[2] += dz;
            ObjMotionHoldEndTenantModel(m);
        }
        prevHalf = half;
    }
}

/* runs the AI and the walking of each tenant that is awake */
void ChrTenantUpdate(void) {
    s32 i;
    if (!(gDebugDispFlags & 2)) {
        return;
    }
    for (i = 0; i < chrTenants->count; i++) {
        TenantChr *o = &chrTenants->chr[i];
        if (!(o->flags & 0x1000)) {
            continue;
        }
        if (!(o->flags & 2)) {
            continue;
        }
        if (o->record != 0) {
            if (EvtScnrFlagGet(0x8C2) != 0) {
                continue;
            }
            if (gMsg.id == 0xC000) {
                continue;
            }
        } else {
            if (EvtScnrFlagGet(0x8C3) != 0) {
                continue;
            }
        }
        if (!(o->flags & 0x20)) {
            continue;
        }
        if ((o->flags2 & 1) && !(o->flags & 0x100)) {
            void *script = (void *)o->motionSets[o->style].motion[o->aiState];

            if (script != 0) {
                do {
                    if ((o->no & 0xF0) == 0xF0) {
                        ChrTenantAiUpdateSpecial(o, script);
                    } else {
                        ChrTenantAiUpdate(o, script);
                    }
                } while (0);
            }
        }
        if (o->flags & 0x20) {
            ChrTenantMoveUpdate(o);
        }
    }
}

/* advances the motion of each tenant and follower */
void ChrTenantUpdateMotions(void) {
    TenantChr *chr = chrTenants->chr;
    s32 i;
    s32 j;

    for (i = 0; i < chrTenants->count; i++) {
        TenantChr *c = &chr[i];

        if (!(c->flags & 0x10)) {
            ChrMotUpdate(c->model);
        } else {
            for (j = 0; j < 4; j++) {
                FieldActorModel *model = ((TenantLine *)c->record)->link[j].model;

                if (model != 0) {
                    ChrMotUpdate(model);
                }
            }
        }
    }
}

/* point 0 is the middle of the tenant's area, 1 to 6 the places of its beat */
void ChrTenantAreaGetPoint(TenantChr *c, s32 point, f32 *out) {
    if (point == 0) {
        out[0] = c->places[c->style]->center[0];
        out[1] = c->places[c->style]->center[1];
        out[2] = c->places[c->style]->center[2];
        return;
    }
    {
        /* the middle and the six places are seven points in a row */
        f32 *from = c->places[c->style]->center + point * 3;

        out[0] = from[0];
        out[1] = from[1];
        out[2] = from[2];
    }
}

/* puts a tenant in the middle of one of its areas, or nowhere */
void ChrTenantSetArea(TenantChr *a, s32 idx) {
    TenantPlaces *m;
    FieldActorModel *p;
    if (idx == 0xFF) {
        a->flags &= 0xEFFF;
        return;
    }
    if ((u32)idx >= 4) {
        a->flags &= 0xEFFF;
        return;
    }
    a->style = idx;
    p = a->model;
    m = a->places[idx];
    p->pos[0] = m->center[0];
    a->flags |= 0x1000;
    p->pos[1] = m->center[1];
    p->pos[2] = m->center[2];
}

/* starts the AI of a run of tenants over, from the one with an id */
void ChrTenantAiRestart(s32 id, s32 count) {
    TenantChr *c = ChrTenantFindById(id);
    s32 i;

    if (c != 0) {
        for (i = 0; i < count; i++, c++) {
            c->aiState = 2;
            c->opDone = 0;
            c->wait = 0;
        }
    }
}

/* the i'th tenant, or 0 */
TenantChr *ChrTenantGet(s32 i) {
    if (i < 0 || i >= chrTenants->count) {
        return 0;
    }
    return &chrTenants->chr[i];
}

/* the i'th tenant, or 0, a second copy */
TenantChr *ChrTenantGetChecked(s32 i) {
    if (i < 0 || i >= chrTenants->count) {
        return 0;
    }
    return &chrTenants->chr[i];
}

/* the entry at an index, and the one with an id */
TenantChr *ChrTenantFindById(s32 id) {
    s32 i;

    for (i = 0; i < chrTenants->count; i++) {
        if (chrTenants->chr[i].no == id) {
            return &chrTenants->chr[i];
        }
    }
    return NULL;
}

/* the tenant that starts an occasion */
TenantChr *ChrTenantFindByMessage(s32 id) {
    s32 n;
    s32 i;
    TenantChr *e;

    n = chrTenants->count;
    for (i = 0; i < n; i++) {
        e = &chrTenants->chr[i];
        if (e->message == id) return e;
    }
    return ((void *)0);
}

/* the next free model set */
void *ChrTenantModelSetAlloc(void) {
    return gChrTenantModelSets->sets[gChrTenantModelSets->count++];
}

/* unlink a move command from a tenant and free it */
void ChrTenantMoveCmdRemove(TenantChr *o, FldMoveCmd *n) {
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

/* a point light for each tenant numbered 240 up */
void ChrTenantLightsSetup(void) {
    s32 n = chrTenants->count;
    s32 i;

    for (i = 0; i < n; i++) {
        TenantChr *o = ChrTenantGetChecked(i);
        FieldLight *node;

        if (o == 0) {
            break;
        }
        if (o->no < 0xF0) {
            continue;
        }
        if (FldPointLightFindById(o->no) != 0) {
            continue;
        }
        node = FldPointLightAdd(o->no);
        node->flags |= 1;
        FldPointLightAttachPart(node, o->model, 1);
        node->pos[0] = 0;
        node->pos[1] = 0;
        node->pos[2] = 0;
        LightSetRangeTenant(node, 100.0f, 500.0f);
        LightSetPositionXYZTenant(node, 0.0f, 0.0f, 0.0f);
        LightSetIntensityTenant(node, 1.0f, 0.0f);
    }
}

/* everyone stops, drops their move commands and starts to fall */
void ChrTenantMoveCmdClearAll(void) {
    s32 n = chrTenants->count;
    s32 i;

    for (i = 0; i < n; i++) {
        TenantChr *o = ChrTenantGetChecked(i);
        FldMoveCmd *cmd;

        if (o == 0) {
            break;
        }
        o->vel[0] = 0;
        o->vel[1] = -20.0f;
        o->vel[2] = 0;
        o->area = 0;
        if (o->moves != 0) {
            cmd = o->moves;
            o->moves = 0;
            do {
                FldMoveCmd *next = cmd->next;
                FldMoveCmdFree(cmd);
                cmd = next;
            } while (cmd != 0);
        }
    }
}

/* queue a move of kind 41 for each follower */
void ChrTenantSlotsMoveAdd41(TenantChr *o, s32 a, s32 b, f32 x, f32 y) {
    s32 i;

    if (o->flags & 0x10) {
        TenantLink *s = ((TenantLine *)o->record)->link;
        for (i = 0; i < 4; i++) {
            if (s[i].model != 0) {
                FldMoveCmdGlobalAdd41(s[i].model, x, y, a, b);
            }
        }
    }
}

/* queue a move of kind 42 for each follower and keep its handle */
void ChrTenantSlotsMoveAdd42(TenantChr *o, s32 a, s32 b, f32 x, f32 y) {
    s32 i;

    if (o->flags & 0x10) {
        TenantLine *s = (TenantLine *)o->record;
        for (i = 0; i < 4; i++) {
            if (s->link[i].model != 0) {
                s->link[i].moveCmd = FldMoveCmdGlobalAdd42(s->link[i].model, x, y, a, b);
            }
        }
    }
}

/* cancel the followers' move commands */
void ChrTenantSlotsMoveCancel(TenantChr *o) {
    s32 i;

    if (o->flags & 0x10) {
        TenantLine *s = (TenantLine *)o->record;
        for (i = 0; i < 4; i++) {
            if (s->link[i].model != 0) {
                FldMoveCmdGlobalCancel(s->link[i].moveCmd);
            }
        }
    }
}

/* set a tenant with followers up again from the map */
void ChrTenantSlotsReload(TenantChr *c) {
    TenantDesc *desc;
    u8 *data;
    s32 count;
    s32 i;

    if (c == 0) {
        return;
    }
    if (c->flags & 0x10) {
        data = FieldMapGetData();
        count = *(s32 *)(data + 0x48);
        desc = (TenantDesc *)(data + *(s32 *)(data + 0x4C));
        i = 0;
        while (i < count) {
            i++;
            if (desc->no != c->no) {
                desc++;
                continue;
            }
            ChrTenantSetup(c, desc, count);
            break;
        }
    }
}

/* room for count walking tracks */
void ChrTenantTrackAlloc(s32 count) {
    chrTenantTracks->count = count;
    if (count != 0) {
        ChrTenantTrack *tracks = (ChrTenantTrack *)FldMemAlloc(count * sizeof(ChrTenantTrack));

        if (tracks != 0) {
            chrTenantTracks->tracks = tracks;
            return;
        }
        chrTenantTracks->count = 0;
        chrTenantTracks->tracks = 0;
    }
}

/* a walking track */
ChrTenantTrack *ChrTenantTrackGet(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x40) {
        return 0;
    }
    return &chrTenantTracks->tracks[i];
}

/* says how many tracks there are, up to 64 */
void ChrTenantTrackSetCount(s32 n) {
    if (n < 0x40) {
        chrTenantTracks->count = n;
    } else {
        chrTenantTracks->count = 0x40;
    }
}
