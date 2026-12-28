/* score 285 - 1 instructions more than the disc, so the shape of the code differs */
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
extern u8 D_0023980B;
extern S239840 D_00239840;
extern S239E58Model *D_00239E58;
extern s32 D_00239E5C;
extern S21BF10Member *func_001CEE38(s32);
extern s32 func_00214B68(void *, f32);
extern void func_0021B808(S21BF10Body *, f32);

void func_0021BF10(void) {
    S21BF10Member *member;
    S239E58Model *model;
    s32 i;
    if (!(D_0023980B & 1)) {
        return;
    }
    for (i = 0; i < D_00239840.count; i++) {
        member = func_001CEE38(i);
        if (member == 0) {
            continue;
        }
        if (!(member->flags & 1)) {
            continue;
        }
        model = D_00239E58;
        if (!(member->flags & 8)) {
            continue;
        }
        switch (D_00239E5C) {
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
                model->sx = 60.0f;
                model->sy = 60.0f;
                model->sz = 60.0f;
                ((s32 (*)(void)) (*((s32 *) 0x10087C)))();
                ((void (*)(s32, f32 *)) (*((s32 *) 0x100A88)))(0, &model->x);
                ((void (*)(s32, s32, s32, s32)) (*((s32 *) 0x100920)))(0, model->unk14, model->unk18, model->unk1C);
                ((void (*)(s32, f32, f32, f32)) (*((s32 *) 0x100938)))(0, model->sx, model->sy, model->sz);
                func_00214B68(((u8 *) member->body) + 0x54, 120.0f);
                ((s32 (*)(void)) (*((s32 *) 0x10080C)))();
                ((void (*)(S239E58Model *)) (*((s32 *) 0x1004A4)))(model);
                break;
            }
            case 2:
                func_0021B808(member->body, 40.0f);
                break;
        }
    }
}
