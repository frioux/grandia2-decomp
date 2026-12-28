#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
    s32 ang[3];
} Model001D7E20;

typedef struct {
    u8 pad0[0x20];
    s32 heading;
    Model001D7E20 *model;
} Chr001D7E20;

typedef struct {
    u8 pad0[0x54];
    void *trail;
} Sub001D7E20;

typedef struct {
    u16 unk0;
    s16 count;
} Motion001D7E20;

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u16 flags;
    u8 padA[2];
    Model001D7E20 *model;
    u8 pad10[4];
    f32 unk14, unk18, unk1C, unk20;
    s32 value;
    s32 unk28;
    f32 unk2C;
    s32 unk30;
    s32 angle;
    f32 pos[3];
    s8 area;
    s8 state;
    u8 pad46[2];
    s16 timer;
    u8 pad4A[2];
    Sub001D7E20 *sub;
    u8 pad50[0x50];
    Motion001D7E20 *motions[4];
} Act001D7E20;

extern void func_001CF6A8(void *trail, f32 *pos, s32 value);
extern s32 ChrTenantFindAreaPoint(Act001D7E20 *o, f32 *pos, s32 arg2);
extern void ChrTenantAreaGetPoint(Act001D7E20 *o, s32 motion, f32 *pos);
extern f32 VuVecDot(f32 *a, f32 *b);
extern f32 func_00214870(f32 x);

s32 func_001D7E20(void *arg0, Act001D7E20 *o, s32 mode, s32 frames) {
    f32 pos[3];
    f32 d[4];
    s32 motion;
    Model001D7E20 *m;

    if (o->timer > 0) {
        o->timer--;
        o->unk14 = 1.0f;
        o->unk18 = 0;
        o->unk1C = 0;
        o->unk20 = 0;
        if (o->sub != 0) {
            func_001CF6A8(o->sub->trail, o->model->pos, 0);
        }
    } else if (o->state == 5) {
        o->state = 0;
        o->flags |= 0xC00;
        if (o->flags & 0x4000) {
            o->flags = (o->flags & 0xBFFF) | 1;
        }
        if ((s16)o->flags & 0x8000) {
            o->flags = (o->flags & 0x7FFF) | 4;
        }
        return 0;
    } else {
        o->state = 5;
        o->flags &= 0xF3FF;
        o->timer = frames;
        if (o->flags & 1) {
            o->flags = (o->flags | 0x4000) & 0xF3FE;
        }
        if (o->flags & 4) {
            o->flags = (o->flags & 0xFFFB) | 0x8000;
        }
        switch (mode) {
        case 7:
            if (o->motions[o->area]->count == 0) {
                motion = 1;
            } else {
                motion = (*(s32 (**)(void))0x101970)() % o->motions[o->area]->count + 1;
            }
            break;
        case 8:
            motion = ChrTenantFindAreaPoint(o, pos, 0);
            break;
        case 9:
            motion = ChrTenantFindAreaPoint(o, pos, 1);
            break;
        default:
            motion = mode;
            break;
        }
        ChrTenantAreaGetPoint(o, motion, o->pos);
        m = o->model;
        d[0] = o->pos[0] - m->pos[0];
        d[1] = o->pos[1] - m->pos[1];
        d[2] = o->pos[2] - m->pos[2];
        d[3] = 0;
        func_00214870(VuVecDot(d, d));
        o->unk14 = (*(f32 (**)(f32))0x101994)(VuVecDot(d, d));
        o->unk18 = d[0];
        o->unk1C = d[1];
        o->unk20 = d[2];
    }
    o->angle = o->value * 360.0 / 65536.0;
    return 1;
}
