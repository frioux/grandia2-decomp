#include "common.h"

typedef struct Bigint {
    struct Bigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint;
Bigint *func_002A2C00(void *, s32);
s32 func_002A3560(Bigint *, Bigint *);
Bigint *func_002A35C8(void *ptr, Bigint *a, Bigint *b) {
    Bigint *c;
    s32 i, wa, wb;
    s32 borrow, y;
    u32 *xa, *xae, *xb, *xbe, *xc;
    s32 z;

    i = func_002A3560(a, b);
    if (!i) {
        c = func_002A2C00(ptr, 0);
        c->wds = 1;
        c->x[0] = 0;
        return c;
    }
    if (i < 0) {
        c = a;
        a = b;
        b = c;
        i = 1;
    } else {
        i = 0;
    }
    c = func_002A2C00(ptr, a->k);
    c->sign = i;
    wa = a->wds;
    xa = a->x;
    xae = xa + wa;
    wb = b->wds;
    xb = b->x;
    xbe = xb + wb;
    xc = c->x;
    borrow = 0;
    do {
        y = (*xa & 0xffff) - (*xb & 0xffff) + borrow;
        borrow = y >> 16;
        z = (*xa++ >> 16) - (*xb++ >> 16) + borrow;
        borrow = z >> 16;
        (((u16 *)xc)[1] = (u16) z, ((u16 *)xc)[0] = (u16) y, xc++);
    } while (xb < xbe);
    while (xa < xae) {
        y = (*xa & 0xffff) + borrow;
        borrow = y >> 16;
        z = (*xa++ >> 16) + borrow;
        borrow = z >> 16;
        (((u16 *)xc)[1] = (u16) z, ((u16 *)xc)[0] = (u16) y, xc++);
    }
    while (!*--xc) {
        wa--;
    }
    c->wds = wa;
    return c;
}
