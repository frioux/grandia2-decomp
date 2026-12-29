/* score 405: the order the globals are loaded in and which register holds the texture word. */
#include "common.h"
/* G: 8 */

extern s32 dbgCursorTbp;
extern s32 dbgCursorCbp;
extern s32 dbgPointerMaxX;
extern s32 dbgPointerMaxY;

u64 *dbgCursorDraw(u64 *p, s32 x, s32 y) {
    u32 *w = (u32 *) p;
    u64 tex;
    u64 high;
    s32 temp_new;
    tex = dbgCursorTbp | 0x29404000;
    tex |= 1UL << 61;
    high = 0xE800UL << 20;
    tex |= (((u64) dbgCursorCbp) << 37) | high;
    tex |= 1UL << 52;
    temp_new = (y >> 1) + 0x800;
    x = (x + 0x800) - (dbgPointerMaxX >> 1);
    y = temp_new - (dbgPointerMaxY >> 1);
    p[0] = 0x1000000000000008UL;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = tex;
    p[5] = 6;
    p[6] = 0;
    p[7] = 0x14;
    p[8] = 0x8000000000UL;
    p[9] = 0x3B;
    p[10] = 0x3000040000UL;
    p[11] = 8;
    p[12] = 0x44;
    p[13] = 0x42;
    p[14] = 0x3040B;
    p[15] = 0x7F;
    p[16] = 1;
    p[17] = 0x1A;
    p[18] = 0x40AB400000000001UL;
    p[19] = 0x4343;
    w[40] = 0;
    w[41] = 0;
    w[42] = 0;
    w[43] = 0;
    w[44] = x << 4;
    w[45] = y << 4;
    w[46] = 0xFFFFFF;
    w[47] = 0;
    w[48] = 0xF0;
    w[49] = 0xB0;
    w[50] = 0;
    w[51] = 0;
    w[52] = (x + 0x10) << 4;
    w[53] = (y + 0xC) << 4;
    w[54] = 0xFFFFFF;
    w[55] = 0;
    return p + 28;
}
