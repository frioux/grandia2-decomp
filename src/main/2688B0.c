#include "common.h"

extern void func_0025D860(f32 *);
extern f32 func_0027E660(f32);
extern f32 func_0027EB90(f32);

void func_002688B0(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    func_0025D860(m);
    m[5] = func_0027E660(a);
    m[9] = -func_0027EB90(a);
    m[6] = func_0027EB90(a);
    m[10] = func_0027E660(a);
}

void func_00268948(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    func_0025D860(m);
    m[0] = func_0027E660(a);
    m[8] = func_0027EB90(a);
    m[2] = -func_0027EB90(a);
    m[10] = func_0027E660(a);
}

void func_002689E0(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    func_0025D860(m);
    m[0] = func_0027E660(a);
    m[4] = -func_0027EB90(a);
    m[1] = func_0027EB90(a);
    m[5] = func_0027E660(a);
}
