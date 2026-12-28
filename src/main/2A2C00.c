#include "common.h"

struct _reent;
void *func_0029A158(struct _reent *, u32, u32);
typedef struct _Bigint {
    struct _Bigint *_next;
    s32 _k, _maxwds, _sign, _wds;
    u32 _x[1];
} _Bigint;
struct _reent {
    u8 pad0[0x4C];
    _Bigint **_freelist;
};
_Bigint *func_002A2C00(struct _reent *ptr, s32 k) {
    s32 x;
    _Bigint *rv;

    if (ptr->_freelist == ((void *)0)) {
        ptr->_freelist = (_Bigint **)func_0029A158(ptr, sizeof(_Bigint *), 16);
        if (ptr->_freelist == ((void *)0)) {
            return ((void *)0);
        }
    }

    if ((rv = ptr->_freelist[k]) != 0) {
        ptr->_freelist[k] = rv->_next;
    } else {
        x = 1 << k;
        rv = (_Bigint *)func_0029A158(ptr, 1, sizeof(_Bigint) + (x - 1) * sizeof(rv->_x));
        if (rv == ((void *)0))
            return ((void *)0);
        rv->_k = k;
        rv->_maxwds = x;
    }
    rv->_sign = rv->_wds = 0;
    return rv;
}
