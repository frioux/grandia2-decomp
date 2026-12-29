#include "common.h"

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[4];
    s32 turn;
    u8 pad1C[0x1C];
    s16 unk38;
    u8 pad3A[6];
    f32 unk40;
} Model;

typedef struct Chr {
    u8 pad0[8];
    s16 flags;
    u16 flags2;
    Model *model;
    u8 pad10[8];
    f32 vel[3];
    s32 dir;
    u8 pad28[0x1D];
    s8 state;
    u8 pad46[2];
    u16 time;
} Chr;

extern s32 gChrTenantFidgetSign;

extern void FieldPolarOffset(f32 dist, f32 pitch, f32 yaw, f32 *out);
s32 ChrTenantMoveToward(Chr *, f32 *, s32, s32);

/* Three short movements of a character: a shake, a hop aside and a spin. */
s32 ChrTenantOpFidget(s32 unused, Chr *c, s32 mode, s32 n) {
    f32 at[3];
    f32 speed;
    s32 angle;
    s32 flip;

    /* matching quirk: the amounts are set before the switch */
    s32 on = 8;
    s32 height = 16;
    s32 frames = 16;
    s32 step = 6;

    at[0] = c->model->pos[0];
    at[1] = c->model->pos[1];
    at[2] = c->model->pos[2];
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 6:
    case 7:
        return 0;
    case 3:
    case 4:
    case 5:
        if (c->state == 0x15) {
            if ((s16) c->time >= 4) {
                c->time--;
                if (mode == 3) {
                    s32 d;

                    flip = c->time & 4;
                    if (on == 0) {
                        flip = 0;
                    }
                    if (flip) {
                        gChrTenantFidgetSign = -1;
                    } else {
                        gChrTenantFidgetSign = 1;
                    }
                    d = gChrTenantFidgetSign;
                    at[0] += d;
                    at[1] = c->model->pos[1] + height * d;
                    at[2] += d;
                } else if (mode == 4) {
                    flip = c->time & 2;
                    if (on == 0) {
                        flip = 0;
                    }
                    if (flip) {
                        gChrTenantFidgetSign = -1;
                    } else {
                        gChrTenantFidgetSign = 1;
                    }
                } else if (mode == 5) {
                    switch ((c->time & 0x18) >> 3) {
                    case 0:
                        c->dir += 0x888;
                        break;
                    case 1:
                        c->dir -= 0x888;
                        break;
                    case 2:
                        c->dir -= 0x888;
                        break;
                    case 3:
                        c->dir += 0x888;
                        break;
                    }
                    c->dir = (u16) c->dir;
                }
                if (mode == 4) {
                    speed = 4.0f;
                    angle = 180 - (s32) (c->model->turn * 360.0 / 65536.0);
                    angle += gChrTenantFidgetSign * 90;
                    if (angle < -360) {
                        angle += 360;
                    }
                    if (angle > 360) {
                        angle -= 360;
                    }
                    FieldPolarOffset(speed, 90.0f, angle, at);
                    at[0] = c->model->pos[0] + at[0] * speed;
                    at[1] = c->model->pos[1];
                    at[2] = c->model->pos[2] + at[2] * speed;
                }
            } else {
                c->state = 0;
                c->flags |= 0x80;
                if (c->flags & 0x8000) {
                    c->flags = (c->flags & 0x7FFF) | 4;
                }
                if (c->flags2 & 4) {
                    c->flags2 &= ~4;
                    c->flags |= 0x800;
                }
                c->flags &= ~0x40;
                return 0;
            }
        } else {
            c->state = 0x15;
            c->flags &= ~0x80;
            c->time = frames * n + 2;
            if (c->flags & 4) {
                c->flags = (c->flags & ~0x84) | 0x8000;
            }
            if (c->flags & 0x800) {
                c->flags2 |= 4;
                c->flags &= ~0x800;
            }
            c->flags |= 0x40;
            c->model->unk38 = 1;
            gChrTenantFidgetSign = 1;
            c->model->unk40 = 0.0f;
            if (mode == 3) {
                at[1] = c->model->pos[1] + height;
            } else if (mode == 4) {
                speed = step;
                angle = 180 - (s32) (c->model->turn * 360.0 / 65536.0);
                angle += 90;
                if (angle < -360) {
                    angle += 360;
                }
                if (angle > 360) {
                    angle -= 360;
                }
                FieldPolarOffset(speed, 90.0f, angle, at);
                at[0] = c->model->pos[0] + at[0] * speed;
                at[1] = c->model->pos[1];
                at[2] = c->model->pos[2] + at[2] * speed;
            } else if (mode == 5) {
                c->time = (c->time & ~3) << 1;
            }
        }
        if (mode == 3) {
            ChrTenantMoveToward(c, at, 0x10, 1);
        } else if (mode == 4) {
            ChrTenantMoveToward(c, at, 6, 1);
        } else if (mode == 5) {
            c->vel[0] = 0;
            c->vel[1] = 0;
            c->vel[2] = 0;
        }
        return 1;
    }
}
