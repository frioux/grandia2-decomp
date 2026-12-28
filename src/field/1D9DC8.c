#include "common.h"

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;

typedef struct Mover {
    u8 pad0[0x10];
    f32 speed;
    f32 vel[3];
    u8 pad20[4];
    Model *model;
} Mover;

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

f32 func_00214760(Vec4 *, Vec4 *);
f32 func_00214870(f32);

/* Sets the velocity towards a place on the ground, at most n a frame; says
 * whether it is still further off than that. */
s32 func_001D9DC8(Mover *o, f32 *tgt, s32 n, s32 k) {
    Vec4 d;
    f32 inv, len;

    d.x = tgt[0] - o->model->pos[0];
    d.y = 0.0f;
    d.z = tgt[2] - o->model->pos[2];
    d.w = 0.0f;
    inv = func_00214870(func_00214760(&d, &d));
    len = (*(f32 (**)(f32))0x101994)(func_00214760(&d, &d));
    if ((f32)n < len) {
        o->speed = n;
        o->vel[0] = d.x * inv * n * k;
        o->vel[1] = d.y * inv * n * k;
        o->vel[2] = d.z * inv * n * k;
        return 1;
    }
    o->speed = len;
    o->vel[0] = d.x * k;
    o->vel[1] = d.y * k;
    o->vel[2] = d.z * k;
    return 0;
}
