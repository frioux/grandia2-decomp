/* score 5095: the disc's code also compares and copies 16 bytes at a time with MMI instructions. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

char *strncpy(char *dst0, const char *src0, u32 count) {
    char *dst = dst0;
    const char *src = src0;
    u64 *aligned_dst;
    const u64 *aligned_src;
    if ((!((((u32) src) & 7) | (((u32) dst) & 7))) && (count >= 8)) {
        aligned_dst = (u64 *) dst;
        aligned_src = (const u64 *) src;
        while ((count >= 8) && (!((((*aligned_src) - 0x0101010101010101ULL) & (~(*aligned_src))) & 0x8080808080808080ULL))) {
            do {
            }
            while (0);
            count -= 0x10;
            *(aligned_dst++) = *(aligned_src++);
        }
        dst = (char *) aligned_dst;
        src = (const char *) aligned_src;
    }
    while (count > 0) {
        --count;
        if ((*(dst++) = *(src++)) == '\0') {
            break;
        }
    }
    while ((count--) > 0) {
        *(((char *) aligned_dst)++) = '\0';
    }
    return dst0;
}
