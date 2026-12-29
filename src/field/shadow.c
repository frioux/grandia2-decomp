/*
 * Shadows cast on the ground by objects, the party and the townspeople.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"

typedef struct  {
    u32 flags;
    s32 unk4;
    f32 position[3];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    f32 scale[3];
} ShadowModel;

typedef struct  {
    u8 pad0[8];
    f32 from[3];
    f32 to[3];
    u8 pad20[0x18];
    s16 part;
    u8 pad3A[6];
    f32 time;
    u8 pad44[0x1C];
    f32 size;
} S21B808;

typedef struct  {
    u8 pad0[0x10];
    f32 height;
} S21B808Part;

typedef struct  {
    f32 from[3];
    f32 to[3];
} S23B040;

typedef struct  {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad14[0x1E];
    u16 flags;
    u8 pad34[0x2C];
    f32 angle;
} S21BD60;

typedef struct  {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
} S21BF10Body;

typedef struct  {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x1A];
    S21BF10Body *body;
} S21BF10Member;

typedef struct  {
    u8 pad0[2];
    s16 count;
} S239840;

typedef struct {
    u8 pad0[0xC];
    void *model;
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
    void *model;
    u8 pad10[0x3C];
    ChrPartData *data;
    u8 pad50[0x60];
    f32 time;
} ChrActor;

extern s32 gShadowYaw;
extern s32 gShadowPitch;
extern void * FldPointLightGet(s32);
extern void VecToAngles(void *, s32 *, s32 *);
extern ShadowModel *gShadowModel;
extern S23B040 gShadowJointPose;
extern void MtxTranslateVec(f32 *);
extern void MtxRotateVec(f32 *);
extern void ChrModelGetPartXform(S21B808 *, s32, s32, f32, S23B040 *);
extern S21B808Part *ChrModelGetPartByIndex(S21B808 *, s32);
extern s32 ViewRadiusTest(f32 *, f32);
extern f32 MapPolyGroundHeight(f32 *);
extern u8 gFieldShadowFlags;
extern S239840 gParty;
extern s32 gShadowMode;
extern S21BF10Member *PartyMemberGet(s32);
extern u8 gDebugDispFlags;
extern s32 ChrTenantGetCount(void);
extern ChrActor *ChrTenantGet(s32);

s32 ShadowTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirShadow(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirShadow(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirShadow(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirShadow(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirShadow(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirShadow(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointShadow(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointShadow(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWShadow(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleShadow(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidShadow(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddShadow(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubShadow(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulShadow(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Shadow(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyShadow(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterShadow(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeShadow(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossShadow(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotShadow(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisShadow(f32 *in, f32 *out) {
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

void ShadowUpdateAngles(void) {
    u8 sp[16];
    VecToAngles(FldPointLightGet(1) + 0x10, sp, (sp + 0x4));
    gShadowYaw = (*(s32 *)(sp + 0x4)) + 0x8000;
    gShadowPitch = (*(s32 *)(sp + 0x0));
}

void ShadowDrawModel(S21B808 *obj, f32 size) {
    ShadowModel *model;
    S21B808Part *part;
    s32 index;
    f32 time;
    f32 v[4];
    f32 half;
    s32 visible;
    f32 new_var2; /* matching quirk */
    if (obj == 0) {
        return;
    }
    model = gShadowModel;
    model->flags &= ~1;
    model->flags &= ~2;
    model->flags &= ~4;
    ((void (*)(void)) (*((s32 *) 0x10087C)))();
    ((void (*)(s32)) (*((s32 *) 0x100A98)))(0);
    index = obj->part;
    time = obj->time;
    MtxTranslateVec(obj->from);
    MtxRotateVec(obj->to);
    ChrModelGetPartXform(obj, 0, index, time, &gShadowJointPose);
    MtxTranslateVec(gShadowJointPose.from);
    MtxRotateVec(gShadowJointPose.to);
    ChrModelGetPartXform(obj, 1, index, time, &gShadowJointPose);
    MtxTranslateVec(gShadowJointPose.from);
    MtxRotateVec(gShadowJointPose.to);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    MtxTransformFull(v, v);
    part = ChrModelGetPartByIndex(obj, 1);
    model->position[0] = v[0];
    model->unk18 = gShadowYaw + 0x8000;
    model->position[1] = v[1] - part->height;
    model->position[2] = v[2];
    ((void (*)(void)) (*((s32 *) 0x10080C)))();
    ((s32 (*)(void)) (*((s32 *) 0x10087C)))();
    ((void (*)(s32, f32 *)) (*((s32 *) 0x100A88)))(0, model->position);
    ((void (*)(s32, s32, s32, s32)) (*((s32 *) 0x100920)))(0, model->unk14, model->unk18, model->unk1C);
    half = (obj->size * 0.025f) * 0.5f;
    ((s32 (*)(s32, f32, f32, f32)) (*((s32 *) 0x100938)))(0, half, half, half);
    ((s32 (*)(void)) (*((s32 *) 0x10080C)))();
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    visible = ViewRadiusTest(model->position, obj->size);
    new_var2 = obj->size;
    model->scale[1] = 1.0f;
    half = (new_var2 * 0.025f) * 0.5f;
    model->scale[2] = (model->scale[0] = half);
    if (visible) {
        ((void (*)(ShadowModel *)) (*((s32 *) 0x1004A4)))(model);
    }
}

void ShadowDrawModelOnGround(S21B808 *obj, s32 useGround, f32 radius) {
    float new_var; /* matching quirk */
    ShadowModel *model;
    S21B808Part *part;
    s32 index;
    f32 time;
    f32 v[4];
    f32 half;
    s32 visible;
    if (obj == 0) {
        return;
    }
    model = gShadowModel;
    model->flags &= ~1;
    model->flags &= ~2;
    model->flags &= ~4;
    ((void (*)(void)) (*((s32 *) 0x10087C)))();
    ((void (*)(s32)) (*((s32 *) 0x100A98)))(0);
    index = obj->part;
    time = obj->time;
    MtxTranslateVec(obj->from);
    MtxRotateVec(obj->to);
    ChrModelGetPartXform(obj, 0, index, time, &gShadowJointPose);
    MtxTranslateVec(gShadowJointPose.from);
    MtxRotateVec(gShadowJointPose.to);
    ChrModelGetPartXform(obj, 1, index, time, &gShadowJointPose);
    MtxTranslateVec(gShadowJointPose.from);
    index = 2;
    MtxRotateVec(gShadowJointPose.to);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[index] = 0.0f;
    v[3] = 1.0f;
    MtxTransformFull(v, v);
    part = ChrModelGetPartByIndex(obj, 1);
    model->position[0] = v[0];
    model->unk18 = gShadowYaw + 0x8000;
    model->position[1] = (v[1] - part->height) - 120.0f;
    model->position[index] = v[index];
    ((void (*)(void)) (*((s32 *) 0x10080C)))();
    ((s32 (*)(void)) (*((s32 *) 0x10087C)))();
    ((void (*)(s32, f32 *)) (*((s32 *) 0x100A88)))(0, model->position);
    ((void (*)(s32, s32, s32, s32)) (*((s32 *) 0x100920)))(0, model->unk14, model->unk18, model->unk1C);
    half = (obj->size * 0.025f) * 0.5f;
    ((s32 (*)(s32, f32, f32, f32)) (*((s32 *) 0x100938)))(0, half, half, half);
    (*((s32 (**)(void)) njPopMatrixExSlot))();
    v[0] = 0.0f;
    v[1] = 0.0f;
    new_var = obj->size * 0.025f;
    v[index] = 0.0f;
    model->scale[1] = 1.0f;
    half = new_var;
    half *= 0.5f;
    model->scale[index] = (model->scale[0] = half);
    if (useGround) {
        f32 ground = MapPolyGroundHeight(obj->from);
        model->position[1] -= obj->from[1] - ground;
    }
    visible = ViewRadiusTest(model->position, radius);
    if (visible) {
        ((void (*)(ShadowModel *)) (*((s32 *) 0x1004A4)))(model);
    }
}

void ShadowDrawObj(S21BD60 *obj, f32 size) {
    ShadowModel *model;
    f32 zero[3];
    f32 scale;
    s32 visible;
    if (obj == 0) {
        return;
    }
    model = gShadowModel;
    model->position[0] = obj->x;
    model->flags &= ~1;
    model->flags &= ~2;
    model->flags &= ~4;
    model->position[1] = obj->y - 120.0f;
    model->position[2] = obj->z;
    if (obj->flags & 0x2000) {
        f32 ground = MapPolyGroundHeight(&obj->x);
        model->position[1] -= obj->y - ground;
    }
    model->unk18 = gShadowYaw + 0x8000;
    ((s32 (*)(void)) (*((s32 *) 0x10080C)))();
    ((s32 (*)(void)) (*((s32 *) 0x10087C)))();
    ((void (*)(s32, f32 *)) (*((s32 *) 0x100A88)))(0, &model->position[0]);
    ((void (*)(s32, s32, s32, s32)) (*((s32 *) 0x100920)))(0, model->unk14, model->unk18, model->unk1C);
    scale = size * 0.025f;
    ((void (*)(s32, f32, f32, f32)) (*((s32 *) 0x100938)))(0, scale, scale, scale);
    ((s32 (*)(void)) (*((s32 *) 0x10080C)))();
    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    visible = ViewRadiusTest(&model->position[0], obj->angle);
    model->scale[0] = scale;
    model->scale[1] = 1.0f;
    model->scale[2] = scale;
    if (visible != 0) {
        ((void (*)(ShadowModel *)) (*((s32 *) 0x1004A4)))(model);
    }
}

void ShadowDrawParty(void) {
    S21BF10Member *member;
    ShadowModel *model;
    s32 i;
    if (!(gFieldShadowFlags & 1)) {
        return;
    }
    for (i = 0; i < gParty.count; i++) {
        member = PartyMemberGet(i);
        if (member == 0) {
            continue;
        }
        model = gShadowModel;
        if (!(member->flags & 1)) {
            continue;
        }
        if (!(member->flags & 8)) {
            continue;
        }
        switch (gShadowMode) {
            case 0:
                break;
            case 1: {
                S21BF10Body *body = member->body;
                model->position[0] = body->x;
                model->flags &= ~1;
                model->flags &= ~2;
                model->flags &= ~4;
                model->position[1] = body->y;
                model->position[2] = body->z;
                model->scale[2] = (model->scale[1] = (model->scale[0] = 60.0f));
                ((s32 (*)(void)) (*((s32 *) 0x10087C)))();
                ((void (*)(s32, f32 *)) (*((s32 *) 0x100A88)))(0, &model->position[0]);
                ((void (*)(s32, s32, s32, s32)) (*((s32 *) 0x100920)))(0, model->unk14, model->unk18, model->unk1C);
                ((void (*)(s32, f32, f32, f32)) (*((s32 *) 0x100938)))(0, model->scale[0], model->scale[1], model->scale[2]);
                ViewRadiusTest(((u8 *) member->body) + 0x54, 120.0f);
                ((s32 (*)(void)) (*((s32 *) 0x10080C)))();
                ((void (*)(ShadowModel *)) (*((s32 *) 0x1004A4)))(model);
                break;
            }
            case 2:
                ShadowDrawModel(member->body, 40.0f);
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
                    ShadowDrawModel(actor->model, actor->time);
                    if (actor->data != NULL && actor->data->split != 0) {
                        for (j = 1; j < 4; j++) {
                            void *model = actor->data->parts[j].model;

                            if (model != NULL) {
                                ShadowDrawModel(model, actor->time);
                            }
                        }
                    }
                }
            }
        }
    }
}
