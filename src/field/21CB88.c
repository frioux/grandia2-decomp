#include "common.h"

u8 func_0021CB88(u8 *p) {
    return *(u8 *)(p + 0x0);
}

u32 func_0021CB90(u16 *arg0) {
    return (u16) *arg0 >> 8;
}

s32 *func_0021CBA0(u16 *arg0, s16 arg1) {
    s32 stride = 0;

    if (*arg0 == 0x29) {
        stride = 6;
    }
    if (*arg0 == 0x2A) {
        stride = 7;
    }
    {
        s32 *p = (s32 *)(arg0 + 4);
        return p + stride * arg1;
    }
}

extern void func_0021C500(f32 *, f32 *, f32 *);
extern void func_0021C540(f32 *, f32 *, f32 *);
extern void func_0021C5C0(f32, f32 *);
extern void func_0021C5F0(f32 *, f32 *);
extern f32 func_0021C6F8(f32 *, f32 *);

void func_0021CBD8(f32 *center, f32 *radius, f32 *other, f32 size) {
    f32 diff[4];
    f32 len;
    f32 r;
    float new_var; /* matching quirk */
    f32 sum;
    r = *radius;
    if (size == 0.0f) {
        return;
    }
    func_0021C540(diff, center, other);
    len = (*((f32 (**)(f32)) 0x101994))(func_0021C6F8(diff, diff));
    sum = len + r;
    if ((sum < size) || ((len + size) < r)) {
        if (sum < size) {
            func_0021C5F0(center, other);
            *radius = size;
        }
        return;
    }
    sum = (sum + size) * 0.5f;
    *radius = sum;
    if (__builtin_fabsf(len) > 0.001f) {
        new_var = (sum - size) / len;
  do { } while (0); /* matching quirk */
        func_0021C5C0(new_var, diff);
        func_0021C500(center, other, diff);
    }
}
