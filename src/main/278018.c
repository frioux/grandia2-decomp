#include "common.h"

extern void *memcpy(void *, const void *, unsigned int);

s32 func_00278018(void) {
    return 0x1;
}

void func_00278020(void) {
}

s32 func_00278028(u8 *d0, s32 n0, u8 *d1, s32 n1, u8 *s0, s32 m0, u8 *s1, s32 m1) {
    if (n0 + n1 < m0 + m1) {
        return 0;
    } else {
        if (m0 >= n0) {
            memcpy(d0, s0, n0);
            memcpy(d1, s0 + n0, m0 - n0);
            memcpy(d1 + m0 - n0, s1, m1);
        } else if (m1 >= n0 - m0) {
            memcpy(d0, s0, m0);
            memcpy(d0 + m0, s1, n0 - m0);
            memcpy(d1, s1 + n0 - m0, m1 - (n0 - m0));
        } else {
            memcpy(d0, s0, m0);
            memcpy(d0 + m0, s1, m1);
        }
        return m0 + m1;
    }
    return 0;
}
