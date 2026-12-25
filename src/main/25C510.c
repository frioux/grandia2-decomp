#include "common.h"

extern void func_0025C450(f32, f32, f32);
extern float sqrtf(float);

void func_0025C510(s32 unused, f32 *v) {
    func_0025C450(v[0], v[1], v[2]);
}

f32 func_0025C520(f32 *v) {
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}
