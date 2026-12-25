#include "common.h"

extern void func_0017DAF8(f32 *);
extern void func_0017DB58(s32, s32, s32);

void func_0017DD10(f32 x, f32 y, f32 z) {
    f32 v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
    func_0017DAF8(v);
}

void func_0017DD48(s32 *args) {
    func_0017DB58(args[0], args[1], args[2]);
}
