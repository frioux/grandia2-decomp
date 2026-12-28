#include "common.h"

typedef struct {
    u8 pad0[8];
    u32 held;
    u8 padC[0x10];
    union {
        u32 any;
        struct {
            s16 x;
            s16 y;
        } axis;
    } stick;
} Pad1CD670;

typedef struct {
    u8 pad0[0x20];
    u16 flags;
} Pack1CD670;

typedef struct {
    u8 pad0[0x58];
    s32 angle;
} Cam1CD670;

typedef struct {
    u8 pad0[4];
    s8 pose;
    u8 pad5[0xB];
    f32 speed;
    f32 vel[3];
    s32 heading;
    u8 pad24[4];
    s32 floor;
} Obj1CD670;

extern Pack1CD670 *D_0023A358;
extern s32 D_002397F8;
extern s8 D_00239840;
extern s32 D_002397F4;
extern s8 D_002397FD;
extern s32 D_00238A68;
extern s8 D_00239804;
extern Obj1CD670 *func_001CEE38(s32 index);
extern void func_002147A0(s32 angle, f32 *a, f32 *b);

/* turns the pad into the leader's velocity and heading */
void func_001CD670(Pad1CD670 *pad, Cam1CD670 *cam) {
    f32 v[2];
    s32 still = 1;
    s32 run = 0;
    f32 x;
    f32 y;
    f32 speed;
    f32 mag;
    f32 dx;
    f32 dz;
    s32 heading;
    Obj1CD670 *o;

    run = (pad->held & 2) != 0 ? still : 0;
    run ^= D_0023A358->flags & 1;
    x = 0.0f;
    y = 0.0f;
    speed = 0.0f;
    if (pad->held & 0x40) {
        x = -1.0f;
    }
    if (pad->held & 0x80) {
        x = 1.0f;
    }
    if (pad->held & 0x10) {
        y = -1.0f;
    }
    if (pad->held & 0x20) {
        y = 1.0f;
    }
    mag = __builtin_fabsf(x) + __builtin_fabsf(y);
    if (0.0f < mag) {
        if (mag == 2.0f) {
            x *= 0.7072f;
            y *= 0.7072f;
        }
        speed = 10.0f;
        still = 0;
        if (run) {
            speed = 30.0f;
        }
    }
    if (pad->stick.any != 0) {
        still = 0;
        x = pad->stick.axis.x;
        y = pad->stick.axis.y;
        speed = (*(f32 (**)(f32))0x101994)(x * x + y * y);
        if (0.1f < speed) {
            x /= speed;
            y /= speed;
        } else {
            x = y = 0.0f;
        }
        if (speed < 10.0f) {
            speed = 0.0f;
            still = 1;
        } else {
            switch (D_002397F8) {
            case 0:
                if (110.0f <= speed) {
                    speed = 30.0f;
                } else {
                    speed = 10.0f;
                }
                break;
            case 1:
                if (run) {
                    speed = 30.0f;
                } else {
                    speed = 10.0f;
                }
                break;
            case 2:
                speed = speed * 30.0f * 0.0078125f;
                break;
            }
        }
    }
    o = func_001CEE38(0);
    if (D_00239840 == 1) {
        still = 1;
    }
    if (o->pose == 4) {
        still = 1;
    }
    if (func_001CEE38(0)->floor == 0) {
        still = 1;
    }
    if (D_002397F4 & 1) {
        still = 1;
    }
    if (still == 0) {
        if (D_002397FD == 1 && (pad->held & 6) == 6) {
            speed = 100.0f;
        }
        if (!(D_00238A68 & 2) && 10.0f < speed) {
            speed = 10.0f;
        }
        if (speed <= 0.1f) {
            speed = 0.0f;
        }
        func_002147A0(cam->angle, &v[0], &v[1]);
        dx = x * v[1] + y * v[0];
        dz = -x * v[0] + y * v[1];
        dz *= speed;
        dx *= speed;
        if (1.0f < y) {
            y = 1.0f;
        }
        if (y < -1.0f) {
            y = -1.0f;
        }
        if (0.0f < x) {
            heading = (s32)((*(f32 (**)(f32))0x101904)(y) * 65536.0 / 6.283184) + 0x8000;
        } else {
            heading = (*(f32 (**)(f32))0x101904)(-y) * 65536.0 / 6.283184;
        }
        o->speed = speed;
        o->vel[0] = dx;
        o->heading = heading + cam->angle;
        o->vel[2] = dz;
    } else {
        if (D_00239804 != 0) {
            return;
        }
        o->vel[2] = 0.0f;
        o->speed = 0.0f;
        o->vel[0] = 0.0f;
    }
    o->vel[1] = 0.0f;
}
