#include "common.h"

extern void func_00185B70(f32 *);

void func_00185D88(f32 x, f32 y, f32 z) {
    f32 v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
    func_00185B70(v);
}
