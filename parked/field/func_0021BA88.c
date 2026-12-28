/* score 10 - near miss, registers or instruction order differ */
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
extern S21B808Model *D_00239E58;
extern S23B040 D_0023B040;
extern s32 D_0023B058;
extern void MtxTranslateVec(f32 *);
extern void MtxRotateVec(f32 *);
extern void func_00216848(S21B808 *, s32, s32, f32, S23B040 *);
extern void MtxTransformFull(f32 *, f32 *);
extern S21B808Part *func_0021C850(S21B808 *, s32);
extern s32 func_00214B68(f32 *, f32);
extern f32 func_001DD530(f32 *);

void func_0021BA88(S21B808 *obj, s32 useGround, f32 radius) {
    float new_var;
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
    model = D_00239E58;
    model->flags &= ~1;
    model->flags &= ~2;
    model->flags &= ~4;
    ((void (*)(void)) (*((s32 *) 0x10087C)))();
    ((void (*)(s32)) (*((s32 *) 0x100A98)))(0);
    index = obj->part;
    time = obj->time;
    MtxTranslateVec(obj->from);
    MtxRotateVec(obj->to);
    func_00216848(obj, 0, index, time, &D_0023B040);
    MtxTranslateVec(D_0023B040.from);
    MtxRotateVec(D_0023B040.to);
    func_00216848(obj, 1, index, time, &D_0023B040);
    MtxTranslateVec(D_0023B040.from);
    index = 2;
    MtxRotateVec(D_0023B040.to);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[index] = 0.0f;
    v[3] = 1.0f;
    MtxTransformFull(v, v);
    part = func_0021C850(obj, 1);
    model->position[0] = v[0];
    model->unk18 = D_0023B058 + 0x8000;
    model->position[1] = (v[1] - part->height) - 120.0f;
    model->position[index] = v[index];
    ((void (*)(void)) (*((s32 *) 0x10087C)))();
    (*((s32 (**)(void)) njPopMatrixExSlot))();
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
        f32 ground = func_001DD530(obj->from);
        if (1) {
        }
        model->position[1] -= obj->from[1] - ground;
    }
    visible = func_00214B68(model->position, radius);
    if (visible) {
        ((void (*)(S21B808Model *)) (*((s32 *) 0x1004A4)))(model);
    }
}
