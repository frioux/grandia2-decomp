#include "common.h"

extern void func_00232078(u32, s32);

void func_00232138(void) {
    func_00232078(0x8CFFF000, 0x10);
}

extern u8 D_0023BA90[];
extern void func_00216848(s32 *, s32, s32, s32);

void func_00232148(s32 *arg0, s32 arg1, s32 arg2) {
    func_00216848(arg0, 0, arg1, arg2);
    (*(void (**)(u8 *))0x100A98)(D_0023BA90);
    (*(void (**)(u8 *, s32, s32, s32))0x100920)(D_0023BA90, arg0[5], arg0[6], arg0[7]);
    (*(void (**)(u8 *, s32, s32))0x100414)(D_0023BA90, arg2, arg2);
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S2321D8;

extern f32 func_00214760(f32 *, f32 *);
extern f32 func_00214870(f32);

void func_002321D8(S2321D8 *dir, s32 *pitch, s32 *yaw) {
    f32 v[4];
    f32 x = dir->x;
    f32 y = dir->y;
    f32 z = dir->z;
    f32 length;

    if ((f32)(*(s32 (**)(s32))0x101900)((s32)y) > 0.999999f) {
        *pitch = 0x4000;
        *yaw = 0;
        return;
    }
    v[0] = x;
    v[1] = 0.0f;
    v[2] = z;
    v[3] = 0.0f;
    length = func_00214870(func_00214760(v, v));
    if (z < 0.0f) {
        *yaw = ((*(f32 (**)(f32))0x101908)(-x * length) * 65536.0) / 6.283184;
    } else if (x < 0.0f) {
        *yaw = 0x8000 - (s32)(((*(f32 (**)(f32))0x101908)(-x * length) * 65536.0) / 6.283184);
    } else {
        *yaw = -0x8000 - (s32)(((*(f32 (**)(f32))0x101908)(-x * length) * 65536.0) / 6.283184);
    }
    *pitch = ((*(f32 (**)(f32))0x101908)(y) * 65536.0) / 6.283184;
}

void func_002323D8(S2321D8 *dir, s32 *pitch, s32 *yaw) {
    f32 v[4];
    f32 x = dir->x;
    f32 y = dir->y;
    f32 z = dir->z;
    f32 length;

    if ((f32)(*(s32 (**)(s32))0x101900)((s32)y) > 0.999999f) {
        *pitch = 0x4000;
        *yaw = 0;
        return;
    }
    v[0] = x;
    v[1] = 0.0f;
    v[2] = z;
    v[3] = 0.0f;
    length = func_00214870(func_00214760(v, v));
    if (z < 0.0f) {
        *yaw = ((*(f32 (**)(f32))0x101908)(-x * length) * 65536.0) / 6.283184;
    } else if (x < 0.0f) {
        *yaw = 0x8000 - (s32)(((*(f32 (**)(f32))0x101908)(-x * length) * 65536.0) / 6.283184);
    } else {
        *yaw = -0x8000 - (s32)(((*(f32 (**)(f32))0x101908)(-x * length) * 65536.0) / 6.283184);
    }
    *pitch = ((*(f32 (**)(f32))0x101908)(y) * 65536.0) / 6.283184;
}

void func_002325D8(f32 x, f32 y, f32 z, s32 *pitch, s32 *yaw) {
    f32 length;
    f32 unused[4];

    if (__builtin_fabsf(y) > 0.999999f) {
        *pitch = 0x4000;
        *yaw = 0;
        return;
    }
    length = func_00214870(x * x + z * z);
    if (z < 0.0f) {
        *yaw = ((*(f32 (**)(f32))0x101908)(-x * length) * 65536.0) / 6.283184;
    } else if (x < 0.0f) {
        *yaw = 0x8000 - (s32)(((*(f32 (**)(f32))0x101908)(-x * length) * 65536.0) / 6.283184);
    } else {
        *yaw = -0x8000 - (s32)(((*(f32 (**)(f32))0x101908)(-x * length) * 65536.0) / 6.283184);
    }
    *pitch = ((*(f32 (**)(f32))0x101908)(y) * 65536.0) / 6.283184;
}
