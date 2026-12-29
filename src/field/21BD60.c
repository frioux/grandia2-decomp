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
extern S239E58Model *gShadowModel;
extern s32 gShadowYaw;
extern f32 MapPolyGroundHeight(f32 *);
extern s32 ViewRadiusTest(f32 *, f32);

void ShadowDrawObj(S21BD60 *obj, f32 size) {
    S239E58Model *model;
    f32 zero[3];
    f32 scale;
    s32 visible;
    if (obj == 0) {
        return;
    }
    model = gShadowModel;
    model->x = obj->x;
    model->flags &= ~1;
    model->flags &= ~2;
    model->flags &= ~4;
    model->y = obj->y - 120.0f;
    model->z = obj->z;
    if (obj->flags & 0x2000) {
        f32 ground = MapPolyGroundHeight(&obj->x);
        model->y -= obj->y - ground;
    }
    model->unk18 = gShadowYaw + 0x8000;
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
    visible = ViewRadiusTest(&model->x, obj->angle);
    model->sx = scale;
    model->sy = 1.0f;
    model->sz = scale;
    if (visible != 0) {
        ((void (*)(S239E58Model *)) (*((s32 *) 0x1004A4)))(model);
    }
}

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
extern u8 gFieldShadowFlags;
extern S239840 gParty;
extern s32 gShadowMode;
extern S21BF10Member *PartyMemberGet(s32);
extern void ShadowDrawModel(S21BF10Body *, f32);

void ShadowDrawParty(void) {
    S21BF10Member *member;
    S239E58Model *model;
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
                model->x = body->x;
                model->flags &= ~1;
                model->flags &= ~2;
                model->flags &= ~4;
                model->y = body->y;
                model->z = body->z;
                model->sz = (model->sy = (model->sx = 60.0f));
                ((s32 (*)(void)) (*((s32 *) 0x10087C)))();
                ((void (*)(s32, f32 *)) (*((s32 *) 0x100A88)))(0, &model->x);
                ((void (*)(s32, s32, s32, s32)) (*((s32 *) 0x100920)))(0, model->unk14, model->unk18, model->unk1C);
                ((void (*)(s32, f32, f32, f32)) (*((s32 *) 0x100938)))(0, model->sx, model->sy, model->sz);
                ViewRadiusTest(((u8 *) member->body) + 0x54, 120.0f);
                ((s32 (*)(void)) (*((s32 *) 0x10080C)))();
                ((void (*)(S239E58Model *)) (*((s32 *) 0x1004A4)))(model);
                break;
            }
            case 2:
                ShadowDrawModel(member->body, 40.0f);
                break;
        }
    }
}
