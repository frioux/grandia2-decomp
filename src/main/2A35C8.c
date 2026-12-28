/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

typedef struct Bigint {
    struct Bigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint;
Bigint *Balloc(void *, s32);
s32 __mcmp(Bigint *, Bigint *);
Bigint *__mdiff(void *ptr, Bigint *a, Bigint *b) {
    Bigint *c;
    s32 i, wa, wb;
    s32 borrow, y;
    u32 *xa, *xae, *xb, *xbe, *xc;
    s32 z;

    i = __mcmp(a, b);
    if (!i) {
        c = Balloc(ptr, 0);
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
    c = Balloc(ptr, a->k);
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
