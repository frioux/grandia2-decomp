#include "common.h"

typedef struct {
    s64 a, b;
} P;
typedef struct {
    s64 pad0;
    s64 a, b;
} D;
extern u8 D_003F36E0[];
extern void func_00279A30(u8 *, P *);

s32 func_00278830(s32 unused, D *d) {
    P p[2];

    func_00279A30(D_003F36E0, p);
    d->a = p[0].a;
    d->b = p[0].b;
    return 1;
}
