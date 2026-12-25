#include "common.h"

/* The constant goes to .rodata (0x1830D8). */
void func_0015F7A8(s32 angle, f32 *s, f32 *c) {
    *s = (*(f32 (**)(f32))0x101978)((f32)((double)angle * 6.283184 * (1.0 / 65536.0)));
    *c = (*(f32 (**)(f32))0x10192C)((f32)((double)angle * 6.283184 * (1.0 / 65536.0)));
}
