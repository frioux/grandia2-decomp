#include "common.h"
#include "battle.h"

extern void func_0015F450(f32 *);
extern void func_0015F4B0(s32, s32, s32);
void func_0015F668(f32 x, f32 y, f32 z) {
    f32 v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
    func_0015F450(v);
}

void func_0015F6A0(s32 *args) {
    func_0015F4B0(args[0], args[1], args[2]);
}
