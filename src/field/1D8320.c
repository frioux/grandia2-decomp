#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
    s32 ang[3];
} Model001D8320;

typedef struct {
    u8 pad0[0x24];
    Model001D8320 *model;
} Chr001D8320;

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u16 flags;
    u8 padA[2];
    Model001D8320 *model;
    u8 pad10[4];
    f32 unk14, unk18, unk1C, unk20;
    s32 value;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    s32 angle;
    f32 pos[3];
    s8 area;
    s8 state;
    u8 pad46[2];
    s16 timer;
    u8 pad4A[0x56];
    struct {
        u16 unk0;
        s16 count;
    } *motions[4];
} Act001D8320;

extern Chr001D8320 *func_001CEE38(s32 index);
extern void func_001DA4A8(f32 dist, f32 pitch, f32 yaw, f32 *out);
extern s32 ChrTenantMoveToward(Act001D8320 *o, f32 *pos, s32 arg2, s32 arg3);


s32 func_001D8320(void *arg0, Act001D8320 *o, s32 range, s32 frames) {
    f32 v[4];
    f32 unused[4];
    f32 dist;
    Model001D8320 *m;
    s32 a;
    s32 b;
    s32 yaw;
    f32 len;

    if (o->timer > 0) {
        o->timer--;
        dist = range;
    } else if (o->state == 7) {
        o->state = 0;
        return 0;
    } else {
        Chr001D8320 *t;

        t = func_001CEE38(0);
        o->state = 7;
        m = o->model;
        o->timer = frames;
        a = 180 - (s32)(m->ang[1] * 360.0 / 65536.0);
        v[0] = t->model->pos[0] - m->pos[0];
        v[1] = t->model->pos[1] - m->pos[1];
        v[2] = -(t->model->pos[2] - m->pos[2]);
        len = (*(f32 (**)(f32))0x100A4C)((*(f32 (**)(f32 *, f32 *))0x100730)(v, v));
        if (len > 0.0f) {
            yaw = (*(f32 (**)(f32))0x101908)(v[0] / len) * 65536.0 / 6.283184;
            if (v[2] < 0.0f) {
                yaw = 0x8000 - yaw;
            }
        }
        b = (s32)(yaw * 360.0 / 65536.0) - a;
        while (b > 360) {
            b -= 360;
        }
        while (b < -360) {
            b += 360;
        }
        if (b > 180) {
            b -= 360;
        } else if (b < -180) {
            b += 360;
        }
        if (b > 90) {
            b = 90;
        } else if (b < -90) {
            b = -90;
        }
        a += b;
        o->angle = a;
        dist = range;
    }
    dist = range;
    func_001DA4A8(dist, 90.0f, o->angle, v);
    o->pos[0] = o->model->pos[0] + v[0] * dist;
    o->pos[1] = o->model->pos[1];
    o->pos[2] = o->model->pos[2] + v[2] * dist;
    ChrTenantMoveToward(o, o->pos, range, 1);
    return 1;
}
