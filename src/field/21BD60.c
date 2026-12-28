#include "common.h"

typedef struct  {
    u32 flags;
    s32 unk4;
    f32 x;
    f32 y;
    f32 z;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    f32 sx;
    f32 sy;
    f32 sz;
} S239E58Model;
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
extern S239E58Model *D_00239E58;
extern s32 D_0023B058;
extern f32 func_001DD530(f32 *);
extern s32 func_00214B68(f32 *, f32);

void func_0021BD60(S21BD60 *obj, f32 size) {
    S239E58Model *model;
    f32 zero[3];
    f32 scale;
    s32 visible;
    if (obj == 0) {
        return;
    }
    model = D_00239E58;
    model->x = obj->x;
    model->flags &= ~1;
    model->flags &= ~2;
    model->flags &= ~4;
    model->y = obj->y - 120.0f;
    model->z = obj->z;
    if (obj->flags & 0x2000) {
        f32 ground = func_001DD530(&obj->x);
        model->y -= obj->y - ground;
    }
    model->unk18 = D_0023B058 + 0x8000;
    ((s32 (*)(void)) (*((s32 *) 0x10080C)))();
    ((s32 (*)(void)) (*((s32 *) 0x10087C)))();
    ((void (*)(s32, f32 *)) (*((s32 *) 0x100A88)))(0, &model->x);
    ((void (*)(s32, s32, s32, s32)) (*((s32 *) 0x100920)))(0, model->unk14, model->unk18, model->unk1C);
    scale = size * 0.025f;
    ((void (*)(s32, f32, f32, f32)) (*((s32 *) 0x100938)))(0, scale, scale, scale);
    ((s32 (*)(void)) (*((s32 *) 0x10080C)))();
    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    visible = func_00214B68(&model->x, obj->angle);
    model->sx = scale;
    model->sy = 1.0f;
    model->sz = scale;
    if (visible != 0) {
        ((void (*)(S239E58Model *)) (*((s32 *) 0x1004A4)))(model);
    }
}
