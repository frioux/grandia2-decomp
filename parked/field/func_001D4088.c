/* Score 3017: 3 instructions shorter than the disc. */
#include "common.h"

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

extern f32 func_00214760(f32 *a, f32 *b);
extern f32 func_00214870(f32 x);
extern void func_001D3988(Model1D4088 *model, s32 motion);
extern f32 func_001D2920(f32 *a, f32 *b);
extern void func_001D52E0(Act1D4088 *o, Step1D4088 *step);

void func_001D4088(Act1D4088 *o, Step1D4088 *step) {
    f32 v[4];
    f32 unused[4];
    Model1D4088 *m;
    if (step == 0) {
        return;
    }
    m = o->model;
    for (;;) {
        for (;;) {
            s32 type = step->type;
            switch (type) {
                case 2:
                    if (step->flags & 0x10) {
                    f32 *to = step->to;
                    f32 speed = step->speed;
                    f32 len;
                    f32 frames;
                    f32 rise;
                    f32 k;
                    v[0] = step->to[0] - m->x;
                    v[1] = to[1] - m->y;
                    v[3] = 0.0f;
                    do {
                    }
                    while (0);
                    v[2] = to[2] - m->z;
                    len = func_00214760(v, v);
                    frames = (*(f32 (**)(f32))0x101994)(len) / speed;
                    rise = (frames * 8.166667f) + ((to[1] - o->model->y) / frames);
                    k = func_00214870(len) * speed;
                    o->speed = speed;
                    o->velY = rise;
                    o->velZ = k * v[2];
                    o->velX = k * v[0];
                    func_001D3988(o->model, 4);
                    if (!(step->flags & 0x20)) {
                        v[1] = 0.0f;
                        (*(void (**)(f32 *, f32 *))0x100AA4)(v, v);
                        if (v[0] > 0.0f) {
                            o->heading = ((s32) (((*(f32 (**)(f32))0x101904)(v[2]) * 65536.0) / 6.283184)) + 0x8000;
                        } else {
                            o->heading = (s32) (((*(f32 (**)(f32))0x101904)(-v[2]) * 65536.0) / 6.283184);
                        }
                    }
                    step->state = 3;
                } else
                    if (step->state == type) {
                    o->velX = 0;
                    o->velY = 0;
                    o->flags |= 0x80;
                    o->velZ = 0;
                    o->speed = 0;
                    step->state = 3;
                } else {
                    f32 *to = step->to;
                    f32 speed = step->speed;
                    f32 len;
                    f32 inv;
                    f32 dist;
                    v[0] = step->to[0] - m->x;
                    v[1] = to[1] - m->y;
                    v[3] = 0.0f;
                    v[2] = to[2] - m->z;
                    len = func_00214760(v, v);
                    inv = func_00214870(len);
                    dist = (*(f32 (**)(f32))0x101994)(len);
                    if (speed < dist) {
                        f32 k = inv * speed;
                        o->speed = speed;
                        o->velY = k * v[1];
                        o->velZ = v[2] * k;
                        o->velX = k * v[0];
                        if (o->flags & 4) {
                            if ((__builtin_fabsf(v[0]) < 0.5f) && (__builtin_fabsf(v[2]) < 0.5f)) {
                                o->speed = dist;
                                o->velX = 0;
                                o->velY = 0;
                                o->velZ = 0;
                                step->state = type;
                                break;
                            }
                        }
                        if (step->flags & 0x20) {
                            o->flags &= 0xFF7F;
                        }
                    } else {
                        o->speed = dist;
                        o->velX = v[0];
                        if (o->flags & 4) {
                            o->velY = 0;
                        } else {
                            o->velY = v[1];
                        }
                        o->velZ = v[2];
                        step->state = 2;
                    }
                }
                    break;
                case 3:
                    if (step->flags & 0x20) {
                    o->flags &= 0xFF7F;
                }
                    if (step->speed <= 0.0f) {
                    o->speed = 0;
                    o->flags |= 0x80;
                    o->velX = 0;
                    do {
                    }
                    while (0);
                    o->velY = 0;
                    o->velZ = 0;
                    step->state = 3;
                } else {
                    o->speed = (*(f32 (**)(f32))0x101994)(func_001D2920(v, v));
                    o->velX = step->to[0];
                    o->velY = step->to[1];
                    o->velZ = step->to[2];
                    step->speed -= 1.0f;
                }
                    break;
            }
            do {
            }
            while (0);
            if (step->state != 3) {
                break;
            }
            func_001D52E0(o, step);
            step = step->next;
            if (step == 0) {
                return;
            }
        }
        step = step->next;
        if (step == 0) {
            return;
        }
        if (!(step->flags & 1)) {
            return;
        }
    }
}
