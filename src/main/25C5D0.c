#include "common.h"

extern void func_0025FF40(s32, s32, s32, s32);

void func_0025C5D0(u32 color) {
    func_0025FF40((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF, color >> 24);
}

#pragma cc 991111-01
#include "ninja.h"

typedef struct {
    f32 m[16];
} Matrix;

typedef struct {
    NJS_VECTOR pos;
    NJS_VECTOR vec;
    s32 roll;
    s32 ang;
    f32 cx, cy;
} Camera;

extern f32 sqrtf(f32);
extern f32 D_002E6B08[];
extern Matrix D_002E6B20;
extern Matrix D_002E6B60;
extern Matrix *D_002E6BA4;
extern f32 D_002E6BB8;
extern f32 D_002E6BBC;
extern f32 D_002E6BC0;
extern s32 D_002E6CD0;
extern Matrix D_002E6CD8;
extern void func_0025A3E0(Matrix *, Matrix *);
extern void func_0025C450(Matrix *, f32, f32, f32);
extern f32 func_0025D600(s32);
extern void func_0026D240(void);

/* what Ninja calls njSetCamera: the view matrix from the eye, the direction and the roll */
void func_0025C5F0(Camera *c) {
    f32 s, co;
    f32 d, h, len;
    f32 sx, cx;
    f32 sy, cy;
    f32 *m = D_002E6B60.m;

    s = func_0025D528(-c->roll);
    co = func_00257DD0(-c->roll);
    d = c->vec.x * c->vec.x + c->vec.z * c->vec.z;
    h = sqrtf(d);
    len = 1.0f / sqrtf(c->vec.y * c->vec.y + d);
    cx = h * len;
    sx = c->vec.y * len;
    if (d > 0.000001f) {
        f32 t = 1.0f / sqrtf(d);

        cy = c->vec.z * t;
        sy = -c->vec.x * t;
    } else {
        sy = 0.0f;
        cy = 1.0f;
    }
    D_002E6BA0 = D_002E6BA4->m;
    D_002E6CD0 = 1;
    m[6] = sx;
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[0] = co * cy - s * sx * sy;
    m[1] = s * cy + co * sx * sy;
    m[2] = -cx * sy;
    m[4] = -s * cx;
    m[5] = co * cx;
    m[8] = co * sy + s * sx * cy;
    m[9] = s * sy - co * sx * cy;
    m[10] = cx * cy;
    m[12] = -c->pos.x * m[0] + -c->pos.y * m[4] + -c->pos.z * m[8];
    m[13] = -c->pos.x * m[1] + -c->pos.y * m[5] + -c->pos.z * m[9];
    m[14] = -c->pos.x * m[2] + -c->pos.y * m[6] + -c->pos.z * m[10];
    m[15] = 1.0f;
    *D_002E6BA4 = D_002E6CD8;
    func_0025C450(D_002E6BA4, -1.0f, -1.0f, 1.0f);
    func_0025A3E0(D_002E6BA4, &D_002E6B60);
    D_002E6B20 = *D_002E6BA4;
    D_002E6B08[0] = D_002E6B08[1] / D_002E6BC0 / (func_0025D600(c->ang / 2) * 2.0f);
    D_002E6BB8 = -c->cx;
    D_002E6BBC = -c->cy;
    func_0026D240();
}
