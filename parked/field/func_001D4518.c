/* Score 2645: register allocation and the order of the float work. */
#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[4];
    s32 angle;
    u8 pad1C[0x16];
    u16 bits;
    u8 pad34[4];
    s16 frame;
} Model1D4518;

typedef struct {
    s16 kind;
    u8 pad2[5];
    u8 flags;
    u8 pad8[0x18];
    f32 move[3];
} Floor1D4518;

typedef struct {
    u8 pad0[7];
    u8 flags;
    u8 pad8[0x4C];
    void *trail;
} Lead1D4518;

typedef struct {
    u8 pad0[6];
    u16 touched;
    u16 flags;
    u16 unkA;
    Model1D4518 *model;
    u8 pad10[4];
    f32 speed;
    f32 vel[3];
    s32 heading;
    u8 pad28[0x1D];
    s8 pose;
    u8 pad46[6];
    Lead1D4518 *lead;
    u8 pad50[0x60];
    f32 radius;
    Floor1D4518 *floor;
    s32 script;
} Obj1D4518;

extern s32 D_00239E84;
extern s32 D_00239E88;
extern void func_001D4088(s32 script);
extern Floor1D4518 *func_001DE748(f32 *pos, f32 *vel, f32 radius);
extern void func_001CF5F0(void *trail, f32 *pos, s32 frame);
extern void func_001D4B08(Obj1D4518 *o);
extern void func_001D3998(Model1D4518 *m, s32 motion);
extern void func_001D39B0();
extern f32 func_00214870(f32 x);

void func_001D4518(Obj1D4518 *o) {
    f32 next[4];
    Model1D4518 *m = o->model;
    Model1D4518 *to;
    Floor1D4518 *floor;
    Lead1D4518 *lead;
    f32 *v;
    f32 x;
    f32 y;
    f32 z;
    f32 len;
    f32 inv;
    s32 slide;
    u32 touch;
    s32 heading;
    if (o->script != 0) {
        func_001D4088(o->script);
    }
    floor = o->floor;
    do {
        if (((floor != 0) && (floor->kind == 0x10)) && (floor->flags & 1)) {
            to = o->model;
            to->pos[0] += floor->move[0];
            to->pos[1] += floor->move[1];
            to->pos[2] += floor->move[2];
        }
    }
    while (0);
    x = o->vel[0];
    z = o->vel[2];
    slide = (*(f32 (**)(f32))0x101994)((x * x) + (z * z));
    v = o->vel;
    do {
    }
    while (0);
    if (o->flags & 4) {
        if ((o->floor != 0) && (slide < 0.01f)) {
            o->vel[1] = 0.0f;
        } else {
            o->vel[1] -= (o->vel[1] == 0.0f) ? (8.166667f) : (16.333334f);
            if (o->vel[1] < (-200.0f)) {
                o->vel[1] = -200.0f;
            }
        }
    }
    x = *(v++);
    y = v[0];
    z = v[1];
    len = (*(f32 (**)(f32))0x101994)(((x * x) + (y * y)) + (z * z));
    if (!(len < 0.01f)) {
        touch = (o->flags >> 10) & 3;
        if (!(o->flags & 0x10)) {
            if (touch & 2) {
                touch |= 4;
            }
        }
        if (touch != 0) {
            D_00239E84 = touch;
            o->floor = func_001DE748(o->model->pos, o->vel, o->radius);
            o->touched = D_00239E88;
            if (D_00239E88 & 4) {
                o->vel[0] = 0.0f;
                o->vel[1] = 0.0f;
                o->vel[2] = 0.0f;
            }
        }
    }
    do {
        if (o->flags & 0x10) {
            o->lead->flags &= 0xF;
            lead = o->lead;
            if (lead->trail != 0) {
                if ((lead->flags & 8) || ((!(o->speed < 0.1f)) && (o->pose != 0x15))) {
                    to = o->model;
                    func_001CF5F0(lead->trail, to->pos, to->frame);
                    o->lead->flags |= 0x10;
                    func_001D4B08(o);
                }
            }
        }
    }
    while (0);
    to = o->model;
    x = o->vel[0];
    y = o->vel[1];
    z = o->vel[2];
    next[0] = to->pos[0] + x;
    next[1] = to->pos[1] + y;
    next[2] = to->pos[2] + z;
    to->pos[0] = next[0];
    to->pos[1] = next[1];
    to->pos[2] = next[2];
    o->speed = (*(f32 (**)(f32))0x101994)(((x * x) + (y * y)) + (z * z));
    do {
    }
    while (0);
    do {
        if (!(o->flags & 0x40)) {
            m->bits |= 0xC00;
            len = (*(f32 (**)(f32))0x101994)((z * z) + (x * x));
            if (o->unkA & 2) {
                do {
                }
                while (0);
                func_001D3998(m, 4);
            } else
                if (len < 0.01f) {
                func_001D3998(m, 1);
            } else
                if (len < 0.1f) {
                do {
                }
                while (0);
                func_001D3998(m, 1);
            } else
                if (len < 11.99f) {
                func_001D3998(m, 2);
            } else {
                func_001D3998(m, 3);
            }
        }
    }
    while (0);
    do {
    }
    while (0);
    if (o->flags & 0x80) {
        len = (z * z) + (x * x);
        if (!((*(f32 (**)(f32))0x101994)(len) < 0.1f)) {
            inv = func_00214870(len);
            z *= inv;
            x *= inv;
            if (1.0f < z) {
                z = 1.0f;
            }
            if (z < (-1.0f)) {
                z = -1.0f;
            }
            do {
                if (0.0f < x) {
                    heading = -((s32) (((*(f32 (**)(f32))0x101904)(-z) * 65536.0) / 6.283184));
                } else {
                    heading = ((*(f32 (**)(f32))0x101904)(-z) * 65536.0) / 6.283184;
                }
            }
            while (0);
            o->heading = heading;
        }
    }
    o->heading &= 0xFFFF;
    if (o->heading & 0x8000) {
        o->heading += 0xFFFF0000;
    }
    do {
    }
    while (0);
    o->model->angle = (o->heading - 0x8000) & 0xFFFF;
    func_001D39B0(m, touch);
    if ((o->floor != 0) && (o->script == 0)) {
        if (0.5f < (*(f32 (**)(f32))0x101994)((x * x) + (z * z))) {
            o->vel[0] *= 0.5f;
            o->vel[2] *= 0.5f;
        } else {
            o->vel[0] = (o->vel[2] = 0.0f);
        }
    }
}
