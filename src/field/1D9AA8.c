#include "common.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;

typedef struct Chr {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    Model *model;
    u8 pad10[4];
    f32 speed;
    f32 vel[3];
    u8 pad24[0x14];
    f32 from[3];
    u8 pad44[0x70];
    s32 area;
} Chr;

f32 func_00214760(Vec4 *, Vec4 *);
f32 func_00214870(f32);

#define SQRT(x) (*(f32 (**)(f32))0x101994)(x)

/* Sets a character's velocity towards a place, at most n a frame. */
s32 func_001D9AA8(Chr *c, f32 *tgt, s32 n, s32 k) {
    Vec4 d;
    f32 *pos;
    f32 sq, len;
    f32 inv;
    f32 s;
    f32 vy;
    f32 gy;
    f32 ty;
    f32 diff;

    if (n == 0) {
        return 0;
    }
    pos = c->model->pos;
    d.x = tgt[0] - pos[0];
    d.y = 0.0f;
    d.z = tgt[2] - pos[2];
    d.w = 0.0f;
    if (c->flags & 0x2000) {
        sq = func_00214760(&d, &d);
        inv = func_00214870(sq);
        len = SQRT(sq);
        if (n < len) {
            s = inv * n;
            c->vel[0] = d.x * s;
            c->vel[2] = d.z * s;
            vy = c->vel[1];
            if (vy <= 0.0f) {
                if (c->area != 0) {
                    c->vel[1] = 0.0f;
                    return 0;
                }
                gy = c->model->pos[1];
                if (0.0f <= gy) {
                    ty = c->from[1];
                    if (0.0f <= ty) {
                        diff = gy - ty;
                    } else {
                        diff = gy + __builtin_fabsf(ty);
                    }
                } else {
                    if (!(0.0f <= c->from[1])) {
                        diff = __builtin_fabsf(c->from[1]) - __builtin_fabsf(gy);
                    }
                }
                if (__builtin_fabsf(diff) > 16.333334f) {
                    if (diff < __builtin_fabsf(vy)) {
                        c->vel[1] = -diff + 16.333334f;
                        return 0;
                    }
                } else {
                    c->vel[1] = 0.0f;
                    return 0;
                }
            }
            return 1;
        }
        c->vel[0] = d.x;
        if (c->flags & 4) {
            c->vel[1] = 0.0f;
        } else {
            c->vel[1] = d.y;
        }
        c->vel[2] = d.z;
        return 0;
    }
    sq = func_00214760(&d, &d);
    inv = func_00214870(sq);
    len = SQRT(sq);
    if (!(c->flags & 4)) {
        d.y = tgt[1] - pos[1];
    }
    if (n < len) {
        s = inv * n;
        c->vel[0] = d.x * s * k;
        c->vel[1] = d.y * s * k;
        c->vel[2] = d.z * s * k;
        if (c->flags & 4) {
            if (__builtin_fabsf(d.x) < 0.5f && __builtin_fabsf(d.z) < 0.5f) {
                c->speed = len;
                c->vel[0] = 0.0f;
                c->vel[1] = 0.0f;
                c->vel[2] = 0.0f;
                return 0;
            }
        }
        return 1;
    }
    c->vel[0] = d.x * k;
    c->vel[1] = d.y * k;
    c->vel[2] = d.z * k;
    return 0;
}
