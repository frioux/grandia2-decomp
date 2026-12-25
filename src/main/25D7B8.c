#include "common.h"

extern void func_0025D690(f32, f32, f32);

void func_0025D7B8(s32 unused, f32 *v) {
    func_0025D690(v[0], v[1], v[2]);
}

extern f32 *D_002E6BA0;

void func_0025D7C8(f32 *m) {
    f32 t01, t02, t03, t12, t13, t23;

    if (m == 0) {
        m = D_002E6BA0;
    }
    t01 = m[1];
    t02 = m[2];
    t03 = m[3];
    t12 = m[6];
    t13 = m[7];
    t23 = m[11];
    m[1] = m[4];
    m[2] = m[8];
    m[3] = m[12];
    m[6] = m[9];
    m[7] = m[13];
    m[11] = m[14];
    m[4] = t01;
    m[8] = t02;
    m[12] = t03;
    m[9] = t12;
    m[13] = t13;
    m[14] = t23;
}
