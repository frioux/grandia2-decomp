/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

s32 hi0bits(u32);
typedef struct _Bigint {
    struct _Bigint *_next;
    s32 _k, _maxwds, _sign, _wds;
    u32 _x[1];
} _Bigint;
union double_union {
    double d;
    u32 i[2];
};
double b2d(_Bigint *a, s32 *e) {
    u32 *xa, *xa0, w, y, z;
    s32 k;
    union double_union d;

    xa0 = a->_x;
    xa = xa0 + a->_wds;
    y = *--xa;
    k = hi0bits(y);
    *e = 32 - k;
    if (k < 11) {
        (d .i[1]) = 0x3ff00000 | y >> (11 - k);
        w = xa > xa0 ? *--xa : 0;
        (d .i[0]) = y << ((32 - 11) + k) | w >> (11 - k);
        goto ret_d;
    }
    z = xa > xa0 ? *--xa : 0;
    if (k -= 11) {
        (d .i[1]) = 0x3ff00000 | y << k | z >> (32 - k);
        y = xa > xa0 ? *--xa : 0;
        (d .i[0]) = z << k | y >> (32 - k);
    } else {
        (d .i[1]) = 0x3ff00000 | y;
        (d .i[0]) = z;
    }
ret_d:
    return d.d;
}
