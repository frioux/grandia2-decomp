/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

struct _reent;
void Bfree(void *, void *);
typedef struct _Bigint {
    struct _Bigint *_next;
    s32 _k, _maxwds, _sign, _wds;
    u32 _x[1];
} _Bigint;
struct _reent;
_Bigint *Balloc(struct _reent *, s32);
void *memcpy(void *, const void *, u32);
_Bigint *multadd(struct _reent *ptr, _Bigint *b, s32 m, s32 a) {
    s32 i, wds;
    u32 *x, y;
    u32 xi, z;
    _Bigint *b1;

    wds = b->_wds;
    x = b->_x;
    i = 0;
    do {
        xi = *x;
        y = (xi & 0xffff) * m + a;
        z = (xi >> 16) * m + (y >> 16);
        a = (s32)(z >> 16);
        *x++ = (z << 16) + (y & 0xffff);
    } while (++i < wds);
    if (a) {
        if (wds >= b->_maxwds) {
            b1 = Balloc(ptr, b->_k + 1);
            memcpy((char *)&b1 ->_sign, (char *)& b->_sign, b->_wds * sizeof(s32) + 2 * sizeof(s32));
            Bfree(ptr, b);
            b = b1;
        }
        b->_x[wds++] = a;
        b->_wds = wds;
    }
    return b;
}
