/* score 210, 24 rows differ: register allocation or operands only. */
#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    f32 px, py;
    u8 pad24[4];
    u16 scaleOn;
    u8 pad2A[2];
    f32 sx, sy, ox, oy;
    u16 fadeOn;
    u8 pad3E[2];
    f32 cx, cy, a, b, c, d;
} S;

void func_0026B088(S *s, f32 *x, f32 *y) {
    f32 u = *x - s->px;
    f32 v = *y - s->py;

    if (s->fadeOn == 1) {
        f32 k = s->a + s->b + s->c + s->d;

        u = (u - s->cx) * k + s->cx;
        v = (v - s->cy) * k + s->cy;
    }
    if (s->scaleOn == 1) {
        u = (u - s->ox) * s->sx + s->ox;
        v = (v - s->oy) * s->sy + s->oy;
    }
    *x = u;
    *y = v;
}
