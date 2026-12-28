#include "common.h"

extern void func_0025D860(f32 *);
extern f32 cosf(f32);
extern f32 sinf(f32);

void func_002688B0(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    func_0025D860(m);
    m[5] = cosf(a);
    m[9] = -sinf(a);
    m[6] = sinf(a);
    m[10] = cosf(a);
}

void func_00268948(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    func_0025D860(m);
    m[0] = cosf(a);
    m[8] = sinf(a);
    m[2] = -sinf(a);
    m[10] = cosf(a);
}

void func_002689E0(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    func_0025D860(m);
    m[0] = cosf(a);
    m[4] = -sinf(a);
    m[1] = sinf(a);
    m[5] = cosf(a);
}
