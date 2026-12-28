/* score 1400. One fewer saved register is used. */
#include "common.h"

typedef struct Light {
    u8 pad0[0x44];
    f32 pos[3];
    u8 pad50[0x10];
    f32 color[3];
} Light;

typedef struct Pulse {
    f32 v[3];
    f32 speed;
    f32 frames;
} Pulse;

typedef struct Task {
    u8 unk0[3];
    s8 kind;
    s8 state;
    u8 pad5;
    s16 time;
    u8 pad8[4];
    Pulse pulse;
} Task;

f32 func_00214870(f32);
Light *func_00212DB8(void);

#define SINE(x) (*sine)(x)

/* One frame of moving the light towards a place, or of pulsing its colour. */
void FldMoveCmdUpdateGlobal3(Task *o) {
    f32 x, y, z;

    Pulse *p;
    s32 kind = o->kind;

    switch (kind) {
    case 1: {
        Light *l = func_00212DB8();
        f32 len2, inv, speed, k;

        p = &o->pulse;

        if (o->state == 0) {
            o->state++;
        }
        x = o->pulse.v[0] - l->pos[0];
        y = o->pulse.v[1] - l->pos[1];
        z = o->pulse.v[2] - l->pos[2];
        len2 = x * x + y * y + z * z;
        speed = p->speed;
        inv = func_00214870(len2);
        if (speed < (*(f32 (**)(f32))0x101994)(len2)) {
            k = inv * speed;
            l->pos[0] += x * k;
            l->pos[1] += y * k;
            l->pos[2] += z * k;
        } else {
            l->pos[0] = o->pulse.v[0];
            l->pos[1] = o->pulse.v[1];
            l->pos[2] = o->pulse.v[2];
            o->state = 3;
        }
        break;
    }
    case 2: {
        Light *l;
        f32 (**sine)(f32) = (f32 (**)(f32))0x101978;
        f32 a;

        p = &o->pulse;
        l = func_00212DB8();

        if (o->state == 0) {
            o->state++;
        }
        a = (f32)(6.283 / (double)p->speed) * o->time;
        x = o->pulse.v[0];
        y = o->pulse.v[1];
        z = o->pulse.v[2];
        l->color[0] = SINE(a) * x;
        l->color[1] = SINE(a) * y;
        l->color[2] = SINE(a) * z;
        if (o->state == kind) {
            l->color[2] = 0.0f;
            l->color[0] = 0.0f;
            l->color[1] = 0.0f;
            o->state = 3;
        } else {
            o->time++;
            if (p->frames != 0.0f && p->frames < o->time) {
                o->state = kind;
            }
        }
        break;
    }
    }
}
