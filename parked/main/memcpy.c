/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* score 700: the 128-bit loop only matches with volatile pointers; the
 * -1 loop constant sits in another register. */
#include "common.h"

void *memcpy(void *dst0, const void *src0, s32 len) {
    u8 *dst = dst0;
    const u8 *src = src0;
    volatile s128 *aligned_dst;
    volatile const s128 *aligned_src;

    if (!(len < 0x20U) && !(((long)src | (long)dst) & 0xF)) {
        aligned_dst = (s128 *)dst;
        aligned_src = (const s128 *)src;
        while (len >= 0x20U) {
            *aligned_dst++ = *aligned_src++;
            *aligned_dst++ = *aligned_src++;
            len -= 0x20;
        }
        while (len >= 8U) {
            *((long *)aligned_dst)++ = *((long *)aligned_src)++;
            len -= 8;
        }
        dst = (u8 *)aligned_dst;
        src = (const u8 *)aligned_src;
    }
    for (len--; len != -1; len--) {
        *dst++ = *src++;
    }
    return dst0;
}
