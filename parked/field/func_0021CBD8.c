/* score 180 - 1 instructions more than the disc, so the shape of the code differs */
#include "common.h"

extern void func_0021C500(f32 *, f32 *, f32 *);
extern void func_0021C540(f32 *, f32 *, f32 *);
extern void func_0021C5C0(f32, f32 *);
extern void func_0021C5F0(f32 *, f32 *);
extern f32 func_0021C6F8(f32 *, f32 *);

/* grows the sphere (center, *radius) to take in the sphere (other, size) */
void func_0021CBD8(f32 *center, f32 *radius, f32 *other, f32 size) {
    f32 diff[4];
    f32 len;
    f32 r;
    f32 sum;

    r = *radius;
    if (size == 0.0f) {
        return;
    }
    func_0021C540(diff, center, other);
    len = (*(f32 (**)(f32))0x101994)(func_0021C6F8(diff, diff));
    sum = len + r;
    if (sum < size || len + size < r) {
        if (sum < size) {
            func_0021C5F0(center, other);
            *radius = size;
        }
        return;
    }
    sum = (sum + size) * 0.5f;
    *radius = sum;
    if (__builtin_fabsf(len) > 0.001f) {
        func_0021C5C0((sum - size) / len, diff);
        func_0021C500(center, other, diff);
    }
}
