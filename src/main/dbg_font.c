/* The debug font: loading it, drawing characters and strings into a GS packet. */
#include "common.h"
#include "dbg.h"
#include "gs.h"

/* G: 8 */

typedef struct {
    u8 b[0x60];
} Image;

extern void sceGsSetDefLoadImage(Image *, s16, s32, s32, s32, s32, s32, s32);
extern void FlushCache(s32);
extern void sceGsExecLoadImage(Image *, u8 *);
extern void sceGsSyncPath(s32, s32);
extern Image dbgFontLoadImage;
extern Image dbgFontClutLoadImage;

/* The GS settings the debug font is drawn with: its two textures. */
u64 *dbgFontSetup(u64 *p, s64 alpha) {
    p[0] = 0x1000000000000009UL;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = GS_SET_TEX0(dbgFontTbp, 2, 0x13, 10, 10, 1, 0, dbgFontCbp, 2, 0, 0, 4);
    p[5] = 6;
    p[6] = GS_SET_TEX0(dbgFontTbp, 2, 0x14, 10, 10, 1, 0, dbgFontCbp, 2, 0, alpha, 0);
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

u32 *dbgFontPutChar(u32 *packet, s32 x, s32 y, s32 width, s32 height, u8 ch) {
    s32 c = (ch >= 0x7B) ? (ch - 0x3A) : (ch - 0x20);
    s16 row;
    s16 col;
    s32 x0;
    s32 y0;
    s32 h;
    x0 = x + (0x800 - (dbgScreenWidth >> 1));
    y0 = (y >> 1) + (0x800 - (dbgScreenHeight >> 1));
    h = (dbgScreenHeight == 0x1C0) ? height >> 1 : height;
    col = c % 32;
    row = c / 32;
    *((u64 *) packet) = 0x60AB400000000001UL;
    *((u64 *) (packet + 2)) = 0x413413;
    packet[4] = col << 6;
    packet[5] = row << 7;
    packet[6] = 0;
    packet[7] = 0;
    packet[8] = 0xFF;
    packet[9] = 0x40;
    packet[10] = 0x20;
    packet[11] = 0x80;
    packet[12] = x0 << 4;
    packet[13] = y0 << 4;
    packet[14] = 0xFFFFFF;
    packet[15] = 0;
    packet[16] = (col * 4 + 4) << 4;
    packet[17] = (row * 8 + 8) << 4;
    packet[18] = 0;
    packet[19] = 0;
    packet[20] = 0xFF;
    packet[21] = 0xFF;
    packet[22] = 0xFF;
    packet[23] = 0x80;
    packet[24] = (x0 + width) << 4;
    packet[25] = (y0 + h) << 4;
    packet[26] = 0xFFFFFF;
    packet[27] = 0;
    return packet + 28;
}

void dbgFontLoad(void) {
    sceGsSetDefLoadImage(&dbgFontLoadImage, dbgFontTbp, 2, 0x14, 0, 0, 0x80, 0x18);
    FlushCache(0);
    sceGsExecLoadImage(&dbgFontLoadImage, dbgFontImage);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(&dbgFontClutLoadImage, dbgFontCbp, 1, 2, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(&dbgFontClutLoadImage, dbgFontClut);
    sceGsSyncPath(0, 0);
}

void dbgPrint(u8 *s, s32 x, s32 y, s32 attr) {
    dbgPacket = dbgFontSetup(dbgPacket, attr);
    while (*s != 0) {
        dbgPacket = dbgFontPutChar(dbgPacket, x * dbgCellWidth, y * dbgCellHeight, dbgCellWidth, dbgCellHeight, *s++);
        x++;
    }
}

void dbgPrintToPacket(s32 p, u8 *s, s32 x, s32 y, s32 attr) {
    p = dbgFontSetup(p, attr);
    while (*s != 0) {
        p = dbgFontPutChar(p, x * dbgCellWidth, y * dbgCellHeight, dbgCellWidth, dbgCellHeight, *s++);
        x++;
    }
}

void dbgFontInit(s32 a, s32 b) {
    dbgFontTbp = a;
    dbgFontCbp = b;
    dbgFontLoad();
}

s32 dbgPointInRect(s32 x, s32 y, u32 w, u32 h, s32 px, s32 py) {
    w += x;
    h += y;
    if (px >= x && px < w && py >= y && py < h) {
        return 1;
    }
    return 0;
}

void dbgWindowPrint(DbgWindow *w, s32 x, s32 y, char *s, s32 attr) {
    dbgPrint((u8 *)s, w->x + x, w->y + y, attr);
}

DbgQuad *dbgPacketEnd(DbgQuad *p) {
    p->lo = 0x1000000000008000;
    p->hi = 0xE;
    return p + 1;
}
