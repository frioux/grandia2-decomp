#include "common.h"

typedef struct  {
    u8 pad0[8];
    f32 pos[3];
} Model1CE748;
typedef struct  {
    u8 pad0[4];
    s8 pose;
    u8 pad5[3];
    u16 flags;
    u8 padA[2];
    s16 timer;
    u8 padE[2];
    f32 speed;
    f32 vel[3];
    s32 heading;
    Model1CE748 *model;
    s32 floor;
} Obj1CE748;
typedef struct Cmd1CE748 {
    u8 pad0[3];
    s8 kind;
    s8 state;
    u8 flags;
    u8 pad6[6];
    f32 pos[3];
    f32 speed;
    u8 pad1C[8];
    struct Cmd1CE748 *next;
} Cmd1CE748;
typedef struct  {
    u8 pad0;
    u8 flags;
} Pad1CE748;
extern f32 fldMoveJumpVelX;
extern f32 fldMoveJumpVelY;
extern f32 fldMoveJumpVelZ;
extern Pad1CE748 *D_00246D60;
extern void func_001CA6B8(f32 *r, f32 *a, f32 *b);
extern f32 func_001CA870(f32 *a, f32 *b);
extern s32 FldDirXZToAngle(f32 x, f32 z);
extern void func_001CED90(Obj1CE748 *o, Cmd1CE748 *c);
extern f32 VuVecDot(f32 *a, f32 *b);
extern f32 func_00214870(f32 x);

/* one frame of a figure's move command: hop or walk to a point, then settle there */
void FldObjMoveCmdUpdate(Obj1CE748 *o, Cmd1CE748 *c) {
    f32 d[4];
    f32 speed;
    f32 len;
    f32 dist;
    f32 near;
    f32 s;
    f32 inv;
    f32 far;
    f32 *to;
    if (c != 0)
        for (;;) {
            switch (c->kind) {
            case 2:
                if (c->flags & 0x10) {
                    if (!(o->flags & 4)) {
                        c->state = 3;
                    } else if (c->state == 0) {
                        c->state++;
                        to = c->pos;
                        speed = c->speed;
                        func_001CA6B8(d, to, o->model->pos);
                        d[1] = 0.0f;
                        d[3] = 0.0f;
                        len = VuVecDot(d, d);
                        near = (*(f32(**)(f32))0x101994)(len);
                        if (near < 1.0f) {
                            c->state = 3;
                        }
                        inv = near / speed;
                        s = func_00214870(len) * speed;
                        if (1.0f <= inv) {
                            fldMoveJumpVelX = d[0] * s;
                            fldMoveJumpVelY = (inv * 8.166667f) + ((to[1] - o->model->pos[1]) / inv);
                            fldMoveJumpVelZ = d[2] * s;
                        } else {
                            fldMoveJumpVelX = d[0];
                            fldMoveJumpVelY = 0.0f;
                            fldMoveJumpVelZ = d[2];
                        }
                        o->speed = speed;
                        o->vel[0] = fldMoveJumpVelX;
                        o->vel[1] = fldMoveJumpVelY;
                        o->vel[2] = fldMoveJumpVelZ;
                        o->pose = 4;
                        if (!(c->flags & 0x20)) {
                            o->heading = FldDirXZToAngle(fldMoveJumpVelX, fldMoveJumpVelZ);
                        }
                        D_00246D60->flags |= 3;
                    } else if (c->state == 2) {
                        if ((o->timer++) < 30) {
                            o->timer++;
                        } else {
                            D_00246D60->flags &= 0xFC;
                            c->state = 3;
                        }
                    } else if (o->floor != 0) {
                        o->speed = 0.0f;
                        o->pose = 1;
                        o->vel[0] = 0.0f;
                        o->vel[1] = 0.0f;
                        o->vel[2] = 0.0f;
                        o->timer = 0;
                        if (!(c->flags & 0x20)) {
                            o->heading = FldDirXZToAngle(fldMoveJumpVelX, fldMoveJumpVelZ);
                        }
                        c->state = 2;
                    }
                } else if (c->state == 2) {
                    o->flags |= 0x80;
                    o->vel[0] = 0.0f;
                    o->vel[1] = 0.0f;
                    o->vel[2] = 0.0f;
                    o->speed = 0.0f;
                    c->state = 3;
                } else {
                    if (c->state == 0) {
                        c->state++;
                    }
                    speed = c->speed;
                    func_001CA6B8(d, c->pos, o->model->pos);
                    d[3] = 0.0f;
                    far = VuVecDot(d, d);
                    inv = func_00214870(far);
                    dist = (*((f32(**)(f32))0x101994))(far);
                    if (speed < dist) {
                        s = inv * speed;
                        o->speed = speed;
                        o->vel[0] = d[0] * s;
                        o->vel[1] = d[1] * s;
                        o->vel[2] = d[2] * s;
                        if (((o->flags & 4) && (__builtin_fabsf(d[0]) < 0.5f)) &&
                            (__builtin_fabsf(d[2]) < 0.5f)) {
                            o->speed = dist;
                            o->vel[0] = 0.0f;
                            o->vel[1] = 0.0f;
                            o->vel[2] = 0.0f;
                            c->state = 2;
                        } else if (c->flags & 0x20) {
                            o->flags &= 0xFF7F;
                        }
                    } else {
                        o->speed = dist;
                        o->vel[0] = d[0];
                        if (o->flags & 4) {
                            o->vel[1] = 0.0f;
                        } else {
                            o->vel[1] = d[1];
                        }
                        o->vel[2] = d[2];
                        c->state = 2;
                    }
                }
                break;
            case 3:
                to = c->pos;
                {
                    f32 left = c->speed;

                    if (c->flags & 0x20) {
                        o->flags &= 0xFF7F;
                    }
                    if (left <= 0.0f) {
                        o->speed = o->vel[2] = o->vel[1] = o->vel[0] = 0.0f;
                        o->flags |= 0x80;
                        c->state = 3;
                    } else {
                        o->speed = (*((f32(**)(f32))0x101994))(func_001CA870(d, d));
                        o->vel[0] = c->pos[0];
                        o->vel[1] = to[1];
                        o->vel[2] = to[2];
                        c->speed -= 1.0f;
                    }
                }
                break;
            }
            if (c->state == 3) {
                func_001CED90(o, c);
                c = c->next;
                if (c == 0) {
                    break;
                }
                continue;
            }
            c = c->next;
            if (c == 0) {
                break;
            }
            if (!(c->flags & 1)) {
                break;
            }
        }
}
