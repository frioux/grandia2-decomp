#include "common.h"

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[4];
    s32 turn;
    u8 pad1C[0x1C];
    s16 unk38;
    u8 pad3A[6];
    s32 unk40;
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

extern volatile s32 D_00246DA8;

void FieldPolarOffset(f32 *, f32, f32, f32);
s32 ChrTenantMoveToward(Chr *, f32 *, s32, s32);

/* score 1935. Two amounts are kept in registers on the disc, and the sharing of
 * the shared tails differs. */

/* Three short movements of a character: a shake, a hop aside and a spin. */
s32 func_001D9200(s32 unused, Chr *c, s32 mode, s32 n) {
    f32 at[3];
    f32 speed;
    s32 angle;
    s32 on = 8;
    s32 height = 16;
    double new_var;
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
            if (((s16) c->time) >= 4) {
                c->time--;
                if (mode == 3) {
                    s32 d;
                    if ((c->time & 4) && on) {
                        D_00246DA8 = -1;
                    } else {
                        D_00246DA8 = 1;
                    }
                    d = D_00246DA8;
                    at[0] += d;
                    at[2] += d;
                    at[1] = c->model->pos[1] + (d * height);
                } else
                    if (mode == 4) {
                    if ((c->time & 2) && on) {
                        D_00246DA8 = -1;
                    } else {
                        D_00246DA8 = 1;
                    }
                } else
                    if (mode == 5) {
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
                    angle = 180 - ((s32) ((((double) c->model->turn) * 360.0) / 65536.0));
                    angle += 18 * (D_00246DA8 * 5);
                    if (angle < (-360)) {
                        angle += 360;
                    }
                    if (angle > 360) {
                        angle -= 360;
                    }
                    FieldPolarOffset(at, speed, 90.0f, angle);
                    at[0] = c->model->pos[0] + (at[0] * speed);
                    at[1] = c->model->pos[1];
                    at[2] = c->model->pos[2] + (at[2] * speed);
                }
            } else {
                c->state = 0;
                c->flags |= 0x80;
                if (c->flags & 0x8000) {
                    c->flags = (c->flags & 0x7FFF) | 4;
                }
                if (c->flags2) {
                    c->flags2 &= ~4;
                    c->flags |= 0x800;
                }
                c->flags &= ~0x40;
                return 0;
            }
        } else {
            c->state = 0x15;
            c->flags &= ~0x80;
            c->time = (n * height) + 2;
            if (c->flags & 4) {
                c->flags = (c->flags & (~0x84)) | 0x8000;
            }
            if (c->flags & 0x800) {
                c->flags2 |= 4;
                c->flags &= ~0x800;
            }
            c->flags |= 0x40;
            c->model->unk38 = 1;
            D_00246DA8 = 1;
            c->model->unk40 = 0;
            if (mode == 3) {
                at[1] = c->model->pos[1] + height;
            } else
                if (mode == 4) {
                new_var = 360.0;
                speed = 6;
                angle = 270 - ((s32) ((((double) c->model->turn) * new_var) / 65536.0));
                if (angle < (-360)) {
                    if (1) {
                        angle += 360;
                    }
                }
                if (angle > 360) {
                    angle -= 360;
                }
                FieldPolarOffset(at, speed, 90.0f, angle);
                at[0] = c->model->pos[0] + (at[0] * speed);
                at[1] = c->model->pos[1];
                at[2] = c->model->pos[2] + (at[2] * speed);
            } else
                if (mode == 5) {
                c->time = (c->time & (~3)) << 1;
            }
        }
            if (mode == 3) {
            ChrTenantMoveToward(c, at, 0x10, 1);
        } else
            if (mode == 4) {
            ChrTenantMoveToward(c, at, 6, 1);
        } else
            if (mode == 5) {
            c->vel[0] = 0;
            c->vel[1] = 0;
            c->vel[2] = 0;
        }
            return 1;
    }
    return 0;
}
