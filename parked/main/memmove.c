/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* score 2645: the counting loops are set up differently. */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

void *memmove(void *dst_void, const void *src_void, s32 length) {
    char *dst = dst_void;
    const char *src = src_void;
    u128 *aligned_dst;
    const u128 *aligned_src;
    u64 *long_dst;
    const u64 *long_src;
    if ((src < dst) && (dst < (src + length))) {
        src += length;
        dst += length;
        while (length--) {
            *(--dst) = *(--src);
        }
    } else {
        do {
            if ((((u32) length) >= 32) && (!((((u32) src) | ((u32) dst)) & 15))) {
                aligned_src = (const u128 *) src;
                aligned_dst = (u128 *) dst;
                while (((u32) length) >= 32) {
                    *(((u128 *) dst)++) = *(aligned_src++);
                    *(aligned_dst++) = *(((const u128 *) src)++);
                    length -= 32;
                }
                long_dst = (u64 *) aligned_dst;
                long_src = (const u64 *) aligned_src;
                while (((u32) length) >= 8) {
                    *(((u64 *) aligned_dst)++) = *(long_src++);
                    length -= 8;
                }
                dst = (char *) long_dst;
                src = (const char *) long_src;
            }
        }
        while (0);
        while (length--) {
            do {
                *(dst++) = *(src++);
            }
            while (0);
        }
    }
    return dst_void;
}
