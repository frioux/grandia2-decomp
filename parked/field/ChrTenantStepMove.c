/* Score 50: only float registers, the length of the way (f4 on the disc) is allocated too late. */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
} Model1D4088;

typedef struct Step1D4088 {
    u8 pad0[3];
    s8 type;
    s8 state;
    u8 flags;
    u8 pad6[6];
    f32 to[3];
    f32 speed;
    u8 pad1C[8];
    struct Step1D4088 *next;
} Step1D4088;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    Model1D4088 *model;
    u8 pad10[4];
    f32 speed;
    f32 velX;
    f32 velY;
    f32 velZ;
    s32 heading;
} Act1D4088;

extern f32 VuVecDot(f32 *a, f32 *b);
extern f32 InvSqrt(f32 x);
extern void ObjSetMotionTenantModel(Model1D4088 *model, s32 motion, f32 frame);
extern f32 VecDotTenant(f32 *a, f32 *b);
extern void ChrTenantMoveCmdRemove(Act1D4088 *o, Step1D4088 *step);

/* walks a figure along the steps of a path */
void ChrTenantStepMove(Act1D4088 *o, Step1D4088 *step) {
    f32 v[4];
    Model1D4088 *m;
    f32 *to;
    f32 speed;
    f32 len;
    f32 dist;
    f32 inv;
    f32 k;

    if (step == 0) {
        return;
    }
    m = o->model;
    while (step != 0) {
        for (;;) {
            switch (step->type) {
            case 2:
                if (step->flags & 0x10) { 
                    f32 frames;
                    f32 rise;

                    to = step->to;
                    speed = step->speed;
                    v[0] = to[0] - m->x;
                    v[1] = to[1] - m->y;
                    v[2] = to[2] - m->z;
                    v[3] = 0.0f;
                    len = VuVecDot(v, v);
                    frames = sqrtf(len) / speed;
                    rise = frames * 8.166667f + (to[1] - o->model->y) / frames;
                    k = InvSqrt(len) * speed;
                    o->speed = speed;
                    o->velX = v[0] * k;
                    o->velY = rise;
                    o->velZ = v[2] * k;
                    ObjSetMotionTenantModel(o->model, 4, 0.0f);
                    if (!(step->flags & 0x20)) {
                        v[1] = 0.0f;
                        (*(f32 (**)(f32 *))njUnitVectorSlot)(v);
                        if (v[0] > 0.0f) {
                            o->heading = (s32)(acosf(v[2]) * 65536.0 / 6.283184) + 0x8000;
                        } else {
                            o->heading = (s32)(acosf(-v[2]) * 65536.0 / 6.283184);
                        }
                    }
                    step->state = 3;
                } else if (step->state == 2) {
                    o->flags |= 0x80;
                    o->velX = 0.0f;
                    o->velY = 0.0f;
                    o->velZ = 0.0f;
                    o->speed = 0.0f;
                    step->state = 3;
                } else {  to = step->to;
                    speed = step->speed;
                    v[0] = to[0] - m->x;
                    v[1] = to[1] - m->y;
                    v[2] = to[2] - m->z;
                    v[3] = 0.0f;
                    len = VuVecDot(v, v);
                    inv = InvSqrt(len);
                    dist = sqrtf(len);
                    if (dist > speed) {
                        k = inv * speed;
                        o->speed = speed;
                        o->velX = v[0] * k;
                        o->velY = v[1] * k;
                        o->velZ = v[2] * k;
                        if ((o->flags & 4) && __builtin_fabsf(v[0]) < 0.5f && __builtin_fabsf(v[2]) < 0.5f) {
                            o->speed = dist;
                            o->velX = 0.0f;
                            o->velY = 0.0f;
                            o->velZ = 0.0f;
                            step->state = 2;
                        } else if (step->flags & 0x20) {
                            o->flags &= ~0x80;
                        }
                    } else {
                        o->speed = dist;
                        o->velX = v[0];
                        if (o->flags & 4) {
                            o->velY = 0.0f;
                        } else {
                            o->velY = v[1];
                        }
                        o->velZ = v[2];
                        step->state = 2;
                    }
                }
                break;
            case 3: {
     f32 left;
                left = step->speed;
                to = step->to;
                if (step->flags & 0x20) {
                    o->flags &= ~0x80;
                }
                if (left <= 0.0f) {
                    o->flags |= 0x80;
                    o->velX = 0.0f;
                    o->velY = 0.0f;
                    o->velZ = 0.0f;
                    o->speed = 0.0f;
                    step->state = 3;
                } else {
                    o->speed = sqrtf(VecDotTenant(v, v));
                    o->velX = to[0];
                    o->velY = to[1];
                    o->velZ = to[2];
                    step->speed -= 1.0f;
                }
                break; }
            }
            if (step->state == 3) {
                break;
            }
            step = step->next;
            if (step == 0) {
                return;
            }
            if (!(step->flags & 1)) {
                return;
            }
        }
        ChrTenantMoveCmdRemove(o, step);
        step = step->next;
    }
}
