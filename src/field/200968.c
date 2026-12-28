#include "common.h"

typedef struct Desc {
    u16 id;
    u8 kind;
    s8 target;
    u8 number;
    u8 part;
    u8 flags;
    u8 pad7;
    f32 pos[3];
    f32 heading;
    f32 tilt;
    f32 v1C[2];
    f32 v24[5];
    f32 v38[2];
} Desc;

typedef struct Light {
    u16 id;
    u8 kind;
    u8 flags;
    f32 pos[3];
    f32 dir[3];
    f32 v1C[2];
    f32 v24_pad[1];
    f32 v28[5];
    f32 v3C[2];
    void *follow;
} Light;

typedef struct Holder {
    u8 pad0[0xC];
    void *model;
    u8 pad10[0x14];
    void *model24;
} Holder;

void *func_0020DD80(s32);
Holder *func_001D51C8(s32);
Holder *func_0020D248(s32);
void func_002183D0(Light *, void *, s32);

#define TURNS(d) ((s32)((double)(d) * 65536.0 / 360.0))
#define SINE (*(f32 (**)(s32))0x100598)
#define COSINE (*(f32 (**)(s32))0x100A44)
#define TANGENT (*(f32 (**)(s32))0x100A60)
#define SQRT (*(f32 (**)(f32))0x101994)

/* Sets up a light from a map's description of it. */
void func_00200968(Light *o, Desc *d) {
    void *follow = 0;
    Holder *h;
    f32 heading, tilt, x, y, z;

    o->id = d->id;
    o->kind = d->kind + 3;
    o->follow = 0;
    o->flags = d->flags;
    switch (d->target) {
    case 0:
        break;
    case 1:
        follow = func_0020DD80(d->number);
        break;
    case 2:
        h = func_001D51C8(d->number);
        if (h != 0) {
            follow = h->model;
        }
        break;
    case 3:
        h = func_0020D248(d->number);
        if (h != 0) {
            follow = h->model24;
        }
        break;
    }
    if (d->part == 0) {
        o->follow = follow;
    } else {
        func_002183D0(o, follow, d->part);
    }
    o->pos[0] = d->pos[0];
    o->pos[1] = d->pos[1];
    o->pos[2] = d->pos[2];
    tilt = d->tilt;
    heading = d->heading;
    x = COSINE(TURNS(tilt)) * SINE(TURNS(heading));
    z = SINE(TURNS(tilt)) * SINE(TURNS(heading));
    y = -TANGENT(TURNS(heading)) * SQRT(x * x + z * z);
    o->dir[0] = x;
    o->dir[2] = z;
    o->dir[1] = y;
    o->v3C[0] = d->v1C[0];
    o->v3C[1] = d->v1C[1];
    o->v28[0] = d->v24[0];
    o->v28[1] = d->v24[1];
    o->v28[2] = d->v24[2];
    o->v28[3] = d->v24[3];
    o->v28[4] = d->v24[4];
    o->v1C[0] = d->v38[0];
    o->v1C[1] = d->v38[1];
}
