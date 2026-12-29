/* The debug user interface's mouse pointer: its image and reading the mouse. */
#include "common.h"
#include "gs.h"
#include "dbg.h"

/* G: 8 */

typedef struct {
    u8 b[0x60];
} Image;

typedef struct  {
    u8 unk0;
    u8 ready;
    u8 buttons;
    s8 dx;
    s8 dy;
} Report;

extern void sceGsSetDefLoadImage(Image *, s16, s32, s32, s32, s32, s32, s32);
extern void FlushCache(s32);
extern void sceGsExecLoadImage(Image *, u8 *);
extern void sceGsSyncPath(s32, s32);
extern Image dbgCursorLoadImage;
extern Image dbgCursorClutLoadImage;
extern Report dbgMouseReport;

u64 *dbgCursorDraw(u64 *p, s32 x, s32 y) {
    u32 *w = (u32 *) p;

    x -= (dbgPointerMaxX >> 1) - 0x800;
    y = (y >> 1) - ((dbgPointerMaxY >> 1) - 0x800);
    p[0] = 0x1000000000000008UL;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = GS_SET_TEX0(dbgCursorTbp, 1, 0x14, 10, 10, 1, 1, dbgCursorCbp, 2, 0, 0, 1);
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

void dbgCursorLoad(void) {
    sceGsSetDefLoadImage(&dbgCursorLoadImage, dbgCursorTbp, 1, 0x14, 0, 0, 0x10, 0xC);
    FlushCache(0);
    sceGsExecLoadImage(&dbgCursorLoadImage, dbgCursorImage);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(&dbgCursorClutLoadImage, dbgCursorCbp, 1, 2, 0, 0, 8, 2);
    FlushCache(0);
    sceGsExecLoadImage(&dbgCursorClutLoadImage, dbgCursorClut);
    sceGsSyncPath(0, 0);
}

void dbgCursorPut(s32 a, s32 b) {
    dbgCursorPacket = dbgCursorDraw(dbgCursorPacket, a, b);
}

void dbgPointerRead(void) {
    s32 pressed = 0;
    s32 buttons;
    while (dbgMouseRead(&dbgMouseReport), dbgMouseReport.ready != 0) {
        buttons = dbgMouseReport.buttons;
        {
            s32 down = buttons & (buttons ^ dbgMouseButtonsPrev);
            dbgMouseButtons = buttons;
            dbgMouseButtonsDown = down;
            dbgMouseButtonsPrev = buttons;
            pressed |= down;
        }
        if (!((dbgPointer.x == dbgMouseReport.dx) && (dbgPointer.y == dbgMouseReport.dy))) {
            dbgPointer.x += dbgMouseReport.dx;
            dbgPointer.moved = 1;
            dbgPointer.y += dbgMouseReport.dy;
            if (dbgPointer.x < 0) {
                dbgPointer.x = 0;
            } else
                if (dbgPointer.x > dbgPointerMaxX) {
                dbgPointer.x = dbgPointerMaxX;
            }
            if (dbgPointer.y < 0) {
                dbgPointer.y = 0;
            } else
                if (dbgPointer.y > dbgPointerMaxY) {
                dbgPointer.y = dbgPointerMaxY;
            }
        } else {
            dbgPointer.moved = 0;
        }
    }
    dbgPointer.pressed = (dbgMouseButtons & (dbgMouseButtons ^ dbgPointer.previous)) | pressed;
    dbgPointer.held = dbgMouseButtons;
    dbgPointer.previous = dbgMouseButtons;
}

DbgQuad *dbgCursorPacketEnd(DbgQuad *p) {
    p->lo = 0x1000000000008000;
    p->hi = 0xE;
    return p + 1;
}

s32 dbgPointerUpdate(u8 *p) {
    dbgPointerRead();
    dbgCursorPacket = (s32)p;
    if (dbgPointer.unk6 != 0) {
        dbgCursorPut(dbgPointer.x, dbgPointer.y);
    }
    dbgCursorPacket = (s32)dbgCursorPacketEnd((DbgQuad *)dbgCursorPacket);
    return (dbgCursorPacket - (s32)p) >> 4;
}

void dbgPointerInit(s32 a, s32 b, s32 c, s32 d) {
    dbgPointer.x = 0;
    dbgPointer.unk6 = 1;
    dbgPointer.y = 0;
    dbgPointer.held = 0;
    dbgPointer.previous = 0;
    dbgPointer.moved = 0;
    dbgCursorTbp = c;
    dbgCursorCbp = d;
    dbgCursorLoad();
    dbgPointerMaxX = a;
    dbgPointerMaxY = b;
}
