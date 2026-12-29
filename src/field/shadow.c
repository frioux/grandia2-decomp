/*
 * Shadows cast on the ground by objects, the party and the townspeople.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_model.h"
#include "field_party.h"
#include "field_light.h"

typedef struct {
    u8 pad0[0xC];
    ChrModel *model;
} ChrPart;

typedef struct {
    u8 pad0[0x10];
    ChrPart parts[4];
    u8 pad50[4];
    s32 split;
} ChrPartData;

typedef struct {
    u8 pad0[8];
    s16 flags;
    u8 padA[2];
    ChrModel *model;
    u8 pad10[0x3C];
    ChrPartData *data;
    u8 pad50[0x60];
    f32 radius;
} ChrActor;

/* how the party's shadows are drawn */
#define SHADOW_NONE  0
#define SHADOW_PLAIN 1 /* the model where the member stands */
#define SHADOW_MODEL 2 /* under the member's body, turned away from the sun */

#define SHADOW_SCALE 0.025f /* the shadow model's, for a radius of 1 */

extern s32 gShadowYaw; /* of the sun's light */
extern s32 gShadowPitch;
extern NJS_OBJECT *gShadowModel;
extern NodePose gShadowJointPose;
extern u8 gFieldShadowFlags; /* 1: the party's, 2: tenants', 4: those with flag 0x10 */
extern s32 gShadowMode;
extern u8 gDebugDispFlags;

extern void VecToAngles(f32 *direction, s32 *pitch, s32 *yaw);
extern s32 ViewRadiusTest(f32 *centre, f32 radius);
extern f32 MapPolyGroundHeight(f32 *pos);
extern s32 ChrTenantGetCount(void);
extern ChrActor *ChrTenantGet(s32 index);

#define VEC_SUFFIX Shadow
#include "field_vec_funcs.h"

/* takes the direction shadows fall in from the sun */
void ShadowUpdateAngles(void) {
    s32 pitch;
    s32 yaw;

    VecToAngles(FldPointLightGet(1)->direction, &pitch, &yaw);
    gShadowYaw = yaw + 0x8000;
    gShadowPitch = pitch;
}

/* a model's shadow, under its body as its motion now has it */
void ShadowDrawModel(ChrModel *model, f32 size) {
    NJS_OBJECT *shadow;
    FieldNode *body;
    s32 number;
    f32 frame;
    f32 v[4];
    f32 scale;
    s32 visible;

    if (model == NULL) {
        return;
    }
    shadow = gShadowModel;
    shadow->evalflags &= ~FIELD_NODE_NO_TRANSLATE;
    shadow->evalflags &= ~FIELD_NODE_NO_ROTATE;
    shadow->evalflags &= ~FIELD_NODE_NO_SCALE;
    SLOT_AS_INT(njPushMatrixEx)();
    SLOT_AS_INT(njUnitMatrix)(0);
    number = model->motion;
    frame = model->frame;
    MtxTranslateVec(model->pos);
    MtxRotateVec(model->ang);
    ChrModelGetPartXform(model, 0, number, frame, &gShadowJointPose);
    MtxTranslateVec(gShadowJointPose.pos);
    MtxRotateVec(gShadowJointPose.angle);
    ChrModelGetPartXform(model, 1, number, frame, &gShadowJointPose);
    MtxTranslateVec(gShadowJointPose.pos);
    MtxRotateVec(gShadowJointPose.angle);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    MtxTransformFull(v, v);
    body = ChrModelGetPartByIndex(model, 1);
    shadow->pos.x = v[0];
    shadow->ang[1] = gShadowYaw + 0x8000;
    shadow->pos.y = v[1] - body->pos[1];
    shadow->pos.z = v[2];
    SLOT_AS_INT(njPopMatrixEx)();
    SLOT_AS_INT(njPushMatrixEx)();
    SLOT_AS_INT(njTranslateEx)(0, &shadow->pos);
    SLOT_AS_INT(njRotateXYZ)(0, shadow->ang[0], shadow->ang[1], shadow->ang[2]);
    scale = model->radius * SHADOW_SCALE * 0.5f;
    SLOT_AS_INT(njScale)(0, scale, scale, scale);
    SLOT_AS_INT(njPopMatrixEx)();
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    visible = ViewRadiusTest(&shadow->pos.x, model->radius);
    scale = model->radius * SHADOW_SCALE * 0.5f;
    shadow->scl.x = scale;
    shadow->scl.y = 1.0f;
    shadow->scl.z = scale;
    if (visible) {
        SLOT_AS_INT(njCnkModDrawObject)(shadow);
    }
}

/* the same, laid on the ground when `onGround` */
void ShadowDrawModelOnGround(ChrModel *model, s32 onGround, f32 radius) {
    NJS_OBJECT *shadow;
    FieldNode *body;
    s32 number;
    f32 frame;
    f32 v[4];
    f32 scale;

    if (model == NULL) {
        return;
    }
    shadow = gShadowModel;
    shadow->evalflags &= ~FIELD_NODE_NO_TRANSLATE;
    shadow->evalflags &= ~FIELD_NODE_NO_ROTATE;
    shadow->evalflags &= ~FIELD_NODE_NO_SCALE;
    SLOT_AS_INT(njPushMatrixEx)();
    SLOT_AS_INT(njUnitMatrix)(0);
    number = model->motion;
    frame = model->frame;
    MtxTranslateVec(model->pos);
    MtxRotateVec(model->ang);
    ChrModelGetPartXform(model, 0, number, frame, &gShadowJointPose);
    MtxTranslateVec(gShadowJointPose.pos);
    MtxRotateVec(gShadowJointPose.angle);
    ChrModelGetPartXform(model, 1, number, frame, &gShadowJointPose);
    MtxTranslateVec(gShadowJointPose.pos);
    MtxRotateVec(gShadowJointPose.angle);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    MtxTransformFull(v, v);
    body = ChrModelGetPartByIndex(model, 1);
    shadow->pos.x = v[0];
    shadow->ang[1] = gShadowYaw + 0x8000;
    shadow->pos.y = v[1] - body->pos[1] - 120.0f;
    shadow->pos.z = v[2];
    SLOT_AS_INT(njPopMatrixEx)();
    SLOT_AS_INT(njPushMatrixEx)();
    SLOT_AS_INT(njTranslateEx)(0, &shadow->pos);
    SLOT_AS_INT(njRotateXYZ)(0, shadow->ang[0], shadow->ang[1], shadow->ang[2]);
    scale = model->radius * SHADOW_SCALE * 0.5f;
    SLOT_AS_INT(njScale)(0, scale, scale, scale);
    SLOT_AS_INT(njPopMatrixEx)();
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    scale = model->radius * SHADOW_SCALE * 0.5f;
    shadow->scl.x = scale;
    shadow->scl.y = 1.0f;
    shadow->scl.z = scale;
    if (onGround) {
        shadow->pos.y -= model->pos[1] - MapPolyGroundHeight(model->pos);
    }
    if (ViewRadiusTest(&shadow->pos.x, radius)) {
        SLOT_AS_INT(njCnkModDrawObject)(shadow);
    }
}

/* an object's shadow, where the object stands */
void ShadowDrawObj(ChrModel *model, f32 size) {
    NJS_OBJECT *shadow;
    f32 unused[3];
    f32 scale;
    s32 visible;

    if (model == NULL) {
        return;
    }
    shadow = gShadowModel;
    shadow->pos.x = model->pos[0];
    shadow->evalflags &= ~FIELD_NODE_NO_TRANSLATE;
    shadow->evalflags &= ~FIELD_NODE_NO_ROTATE;
    shadow->evalflags &= ~FIELD_NODE_NO_SCALE;
    shadow->pos.y = model->pos[1] - 120.0f;
    shadow->pos.z = model->pos[2];
    if (model->attr & CHR_MODEL_ON_GROUND) {
        shadow->pos.y -= model->pos[1] - MapPolyGroundHeight(model->pos);
    }
    shadow->ang[1] = gShadowYaw + 0x8000;
    SLOT_AS_INT(njPopMatrixEx)();
    SLOT_AS_INT(njPushMatrixEx)();
    SLOT_AS_INT(njTranslateEx)(0, &shadow->pos);
    SLOT_AS_INT(njRotateXYZ)(0, shadow->ang[0], shadow->ang[1], shadow->ang[2]);
    scale = size * SHADOW_SCALE;
    SLOT_AS_INT(njScale)(0, scale, scale, scale);
    SLOT_AS_INT(njPopMatrixEx)();
    unused[0] = 0.0f;
    unused[1] = 0.0f;
    unused[2] = 0.0f;
    visible = ViewRadiusTest(&shadow->pos.x, model->radius);
    shadow->scl.x = scale;
    shadow->scl.y = 1.0f;
    shadow->scl.z = scale;
    if (visible) {
        SLOT_AS_INT(njCnkModDrawObject)(shadow);
    }
}

void ShadowDrawParty(void) {
    FieldActor *member;
    NJS_OBJECT *shadow;
    ChrModel *model;
    s32 i;

    if (!(gFieldShadowFlags & 1)) {
        return;
    }
    for (i = 0; i < gParty.count; i++) {
        member = PartyMemberGet(i);
        if (member == NULL) {
            continue;
        }
        shadow = gShadowModel;
        if (!(member->attr & 1)) {
            continue;
        }
        if (!(member->attr & 8)) {
            continue;
        }
        switch (gShadowMode) {
        case SHADOW_NONE:
            break;
        case SHADOW_PLAIN:
            model = member->model;
            shadow->pos.x = model->pos[0];
            shadow->evalflags &= ~FIELD_NODE_NO_TRANSLATE;
            shadow->evalflags &= ~FIELD_NODE_NO_ROTATE;
            shadow->evalflags &= ~FIELD_NODE_NO_SCALE;
            shadow->pos.y = model->pos[1];
            shadow->pos.z = model->pos[2];
            shadow->scl.z = shadow->scl.y = shadow->scl.x = 60.0f;
            SLOT_AS_INT(njPushMatrixEx)();
            SLOT_AS_INT(njTranslateEx)(0, &shadow->pos);
            SLOT_AS_INT(njRotateXYZ)(0, shadow->ang[0], shadow->ang[1], shadow->ang[2]);
            SLOT_AS_INT(njScale)(0, shadow->scl.x, shadow->scl.y, shadow->scl.z);
            ViewRadiusTest(member->model->centre, 120.0f);
            SLOT_AS_INT(njPopMatrixEx)();
            SLOT_AS_INT(njCnkModDrawObject)(shadow);
            break;
        case SHADOW_MODEL:
            ShadowDrawModel(member->model, 40.0f);
            break;
        }
    }
}

void ShadowDrawTenants(void) {
    s16 mask;
    s32 count;
    s32 i;
    s32 j;
    ChrActor *actor;
    s16 flags;

    if (gDebugDispFlags & 2) {
        mask = (s8) gFieldShadowFlags >> 1;
        if (mask != 0) {
            count = ChrTenantGetCount();
            for (i = 0; i < count; i++) {
                actor = ChrTenantGet(i);
                flags = actor->flags;
                if ((flags & 0x1000) && (flags & 1) && (flags & 8)) {
                    if (actor->flags & 0x10) {
                        if (!(mask & 2)) {
                            continue;
                        }
                    } else {
                        if (!(mask & 1)) {
                            continue;
                        }
                    }
                    ShadowDrawModel(actor->model, actor->radius);
                    if (actor->data != NULL && actor->data->split != 0) {
                        for (j = 1; j < 4; j++) {
                            ChrModel *model = actor->data->parts[j].model;

                            if (model != NULL) {
                                ShadowDrawModel(model, actor->radius);
                            }
                        }
                    }
                }
            }
        }
    }
}
