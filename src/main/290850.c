#include "common.h"
/* G: 8 */

extern s32 dbgFontTbp;
extern s32 dbgFontCbp;

u64 *dbgBoxSetup(u64 *p) {
    u64 lo, hi;

    lo = dbgFontTbp | 0x29320000 | ((u64)1 << 62);
    hi = ((u64)dbgFontCbp << 37) | ((u64)0xD << 31);
    p[0] = 0x1000000000000002;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = lo | hi | ((u64)1 << 52);
    p[5] = 6;
    return p + 6;
}

/* G: 8 */

extern s32 dbgScreenWidth;
extern s32 dbgScreenHeight;

u64 *dbgDrawBox(u64 *packet, s32 x, s32 y, s32 w, s32 h, u8 r, u8 g, u8 b) {
    s32 x1 = x + (0x800 - (dbgScreenWidth >> 1));
    s32 y1 = (y >> 1) + (0x800 - (dbgScreenHeight >> 2));
    s32 x2 = (x1 + w) << 4;
    s32 y2 = (y1 + (h >> 1)) << 4;
    packet[0] = 0x1000000000000003UL;
    packet[1] = 0xE;
    packet[2] = 0x5900000064UL;
    packet[3] = 0x42;
    packet[4] = 0x30000;
    packet[5] = 0x47;
    packet[6] = 1;
    packet[7] = 0x1A;
    packet[8] = 0x40A3400000000001UL;
    packet[9] = 0x4141;
    ((u32 *) packet)[20] = 0xFF;
    ((u32 *) packet)[21] = 0x40;
    ((u32 *) packet)[22] = 0x20;
    ((u32 *) packet)[23] = 0x80;
    x1 <<= 4;
    y1 <<= 4;
    ((u32 *) packet)[24] = x1;
    ((u32 *) packet)[25] = y1;
    ((u32 *) packet)[28] = r;
    ((u32 *) packet)[29] = g;
    ((u32 *) packet)[30] = b;
    ((u32 *) packet)[31] = 0x3F;
    ((u32 *) packet)[32] = x2;
    ((u32 *) packet)[26] = 0xFFFFFF;
    ((u32 *) packet)[27] = 0;
    ((u32 *) packet)[33] = y2;
    ((u32 *) packet)[34] = 0xFFFFFF;
    ((u32 *) packet)[35] = 0;
    return packet + 18;
}
