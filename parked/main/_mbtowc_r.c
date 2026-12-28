/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* score 0, not landed: memchr (hand-written assembly) starts 4-aligned inside
 * the 8-byte padding at the end of this file's .text. */
#include "common.h"
s32 _mbtowc_r(void *r, s32 *pwc, u8 *s, s32 n, int *arg4) {
    s32 dummy;
    if (pwc == ((void *)0)) pwc = &dummy;
    if (s == ((void *)0)) goto zero;
    if (n != 0) goto body;
    return -1;
zero:
    return 0;
body:
    *pwc = *s;
    return *s != 0;
}
