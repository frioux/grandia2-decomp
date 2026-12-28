/* score 1310: register choice for the two texture words and their shared bits. */
#include "common.h"

/* G: 8 */

extern s32 D_004018FC;
extern s32 D_00401900;

/* The GS settings the debug font is drawn with: its two textures. */
u64 *func_0028FE98(u64 *p, s64 alpha) {
    u64 first;
    u64 second;
    u64 high;

    first = D_004018FC | 0x29308000;
    second = D_004018FC | 0x29408000;
    second |= (u64)alpha << 56;
    first |= 1UL << 63;
    high = 0xD000UL << 19;
    first |= ((u64)D_00401900 << 37) | high;
    first |= 1UL << 52;
    second |= ((u64)D_00401900 << 37) | high;
    second |= 1UL << 52;
    p[0] = 0x1000000000000009UL;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = first;
    p[5] = 6;
    p[6] = second;
    p[7] = 6;
    p[8] = 0;
    p[9] = 0x14;
    p[10] = 0x8000000000UL;
    p[11] = 0x3B;
    p[12] = 0x6000200000UL;
    p[13] = 8;
    p[14] = 0x44;
    p[15] = 0x42;
    p[16] = 0;
    p[17] = 0x7F;
    p[18] = 1;
    p[19] = 0x1A;
    return p + 20;
}
