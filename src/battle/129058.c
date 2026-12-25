#include "common.h"

typedef struct {
    u8 pad0[0x70];
    f32 radius;
    u8 pad74[0xC];
    f32 x;
    f32 y;
    f32 z;
} Unk129058;

/* The disc keeps this constant at 0x167B90. */

void func_00129058(Unk129058 *p, f32 dx, f32 dz) {
    f32 x = p->x + dx;
    f32 z = p->z + dz;
    f32 over;
    s32 angle;

    p->x = x;
    p->z = z;
    over = (*(f32 (**)(f32))0x100A4C)(x * x + z * z) + p->radius - 900.0f;
    if (over > 0.0f) {
        angle = (s32)((*(f32 (**)(f32, f32))0x10190C)(p->x, p->z) * 65536.0 / 6.283184);
        p->x -= (*(f32 (**)(s32))0x100A44)(angle) * over;
        p->z -= (*(f32 (**)(s32))0x100598)(angle) * over;
    }
}
