#include "common.h"
#include "slots.h"

typedef struct  {
    u32 flags;
    s32 unk4;
    f32 position[3];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    f32 scale[3];
} S21B808Model;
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
extern S21B808Model *gShadowModel;
extern S23B040 gShadowJointPose;
extern s32 gShadowYaw;
extern void MtxTranslateVec(f32 *);
extern void MtxRotateVec(f32 *);
extern void ChrModelGetPartXform(S21B808 *, s32, s32, f32, S23B040 *);
extern void MtxTransformFull(f32 *, f32 *);
extern S21B808Part *ChrModelGetPartByIndex(S21B808 *, s32);
extern s32 ViewRadiusTest(f32 *, f32);
extern f32 MapPolyGroundHeight(f32 *);

void ShadowDrawModelOnGround(S21B808 *obj, s32 useGround, f32 radius) {
    float new_var; /* matching quirk */
    S21B808Model *model;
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
        ((void (*)(S21B808Model *)) (*((s32 *) 0x1004A4)))(model);
    }
}
