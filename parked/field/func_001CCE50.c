/* Score 160: close; the floor push and the velocity clamp. */
#include "common.h"

typedef struct  {
    u8 pad0[8];
    f32 pos[3];
} Model1CCE50;
typedef struct  {
    s16 type;
    u8 pad2[5];
    u8 flags;
    u8 pad8[0x18];
    f32 move[3];
} Floor1CCE50;
typedef struct  {
    u8 pad0[5];
    u8 unk5;
    s16 mode;
    u16 flags;
    u8 padA[6];
    f32 speed;
    f32 velX;
    f32 velY;
    f32 velZ;
    s32 heading;
    Model1CCE50 *model;
    Floor1CCE50 *floor;
    s32 extra;
} Obj1CCE50;
extern s32 D_00239E84;
extern u8 D_00239E88;
extern void func_00213B48(void);
extern void func_001CE748(Obj1CCE50 *o, s32 extra);
extern Floor1CCE50 *func_001DE748(f32 *pos, f32 *vel, f32 radius);
extern void func_001D1020(Obj1CCE50 *o);
extern void func_001CCBE0(Obj1CCE50 *o, f32 speed);
extern void func_001CCDA0(Obj1CCE50 *o);
extern void func_001CCCA8(Obj1CCE50 *o);
extern void func_001CB900(Model1CCE50 *model);

void func_001CCE50(Obj1CCE50 *o) {
    f32 len;
    f32 x;
    f32 y;
    f32 z;
    f32 flat;
    f32 speed;
    u32 touch;
    Model1CCE50 *m;
    Model1CCE50 *model;
    Floor1CCE50 *floor;
    model = o->model;
    speed = o->speed;
    if (speed > 11.99f) {
        func_00213B48();
    }
    if (o->extra != 0) {
        func_001CE748(o, o->extra);
    }
    floor = o->floor;
    do {
        if (((floor != 0) && (floor->type == 0x10)) && (floor->flags & 1)) {
            do {
            }
            while (0);
            model->pos[0] += floor->move[0];
            model->pos[1] += floor->move[1];
            model->pos[2] += floor->move[2];
        }
    }
    while (0);
    do {
    }
    while (0);
    if (o->flags & 4) {
        if ((floor == 0) || (!(speed < 0.01f))) {
            if (floor != 0) {
                *((volatile f32 *) (&o->velY)) = o->velY - 8.166667f;
            } else {
                *((volatile f32 *) (&o->velY)) = o->velY - 16.333334f;
            }
            if (o->velY < (-200.0f)) {
                o->velY = -200.0f;
            }
        }
    }
    x = o->velX;
    y = o->velY;
    z = o->velZ;
    len = (*((f32 (**)(f32)) 0x101994))(((x * x) + (y * y)) + (z * z));
    do {
    }
    while (0);
    o->unk5 = 0;
    if (!(len < 0.01f)) {
        m = o->model;
        touch = (o->flags >> 10) & 3;
        if (touch & 2) {
            touch |= 4;
        }
        if (touch != 0) {
            D_00239E84 = touch;
            o->floor = func_001DE748(m->pos, &o->velX, 40.0f);
            o->unk5 = D_00239E88;
        }
    }
    func_001D1020(o);
    x = o->velX;
    y = o->velY;
    z = o->velZ;
    len = (*((f32 (**)(f32)) 0x101994))(((x * x) + (y * y)) + (z * z));
    if (0.1f <= len) {
        o->speed = len;
        m = o->model;
        m->pos[0] += o->velX;
        m->pos[1] += o->velY;
        m->pos[2] += o->velZ;
    } else {
        o->speed = 0;
        o->velX = 0;
        o->velY = 0;
        o->velZ = 0;
    }
    o->heading = o->heading & 0xFFFF;
    if (o->heading & 0x8000) {
        o->heading -= 0x10000;
    }
    len = (*((f32 (**)(f32)) 0x101994))((x * x) + (z * z));
    func_001CCBE0(o, len);
    func_001CCCA8(o);
    func_001CCDA0(o);
    func_001CB900(o->model);
    if ((o->floor != 0) && (o->extra == 0)) {
        if (len > 0.5f) {
            o->velX *= 0.5f;
            o->velZ *= 0.5f;
        } else {
            o->velX = 0;
            o->velZ = 0;
        }
    }
}
