#include "common.h"
#pragma oldas

typedef struct Model {
    u8 pad0[0x18];
    s32 turn;
} Model;
typedef struct Chr {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    Model *model;
    u8 pad10[0x14];
    s32 dir;
    u8 pad28[0xC];
    s32 step;
    u8 pad38[0xD];
    s8 state;
    u8 pad46[2];
    s16 time;
} Chr;

/* Turns a character towards an angle, a step of speed degrees a frame. */
s32 ChrTenantOpTurnTo(s32 who, Chr *c, s32 target, s32 speed) {
    s32 d;
    s32 dir;
    s32 room[8]; /* the frame has room for them */

    if (c->time > 0) {
        c->time--;
        c->dir = (((s32) ((((double) c->step) * 65536.0) / 360.0)) + c->dir) & 0xFFFF;
        return 1;
    }
    if (c->state == 0x1C) {
        c->flags |= 0x80;
        c->state = 0;
        c->time = 0;
        c->model->turn = ((s32) ((((double) (target - 180)) * 65536.0) / 360.0)) & 0xFFFF;
        c->dir = ((s32) ((((double) target) * 65536.0) / 360.0)) & 0xFFFF;
        return 0;
    }
    if (speed == 0) {
        c->state = 0;
        c->time = 0;
        c->model->turn = ((s32) ((((double) (target - 180)) * 65536.0) / 360.0)) & 0xFFFF;
        c->dir = ((s32) ((((double) target) * 65536.0) / 360.0)) & 0xFFFF;
        return 0;
    }
    dir = c->dir;
    c->state = 0x1C;
    c->flags &= ~0x80;
    d = target - ((s32) ((((double) dir) * 360.0) / 65536.0));
    while (d > 360) {
        d -= 360;
    }
    while (d < -360) {
        d += 360;
    }
    if (d > 180) {
        d -= 360;
    } else if (d < -180) {
        d += 360;
    }
    c->time = __builtin_fabsf((f32) (d / speed));
    c->dir = (dir + ((s32) ((((double) (d % speed)) * 65536.0) / 360.0))) & 0xFFFF;
    if (d > 0) {
        c->step = speed;
    } else {
        c->step = -speed;
    }
    return 1;
}
