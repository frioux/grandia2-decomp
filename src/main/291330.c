#include "common.h"
/* G: 8 */

typedef struct {
    u8 b[0x60];
} Image;
extern void sceGsSetDefLoadImage(Image *, s16, s32, s32, s32, s32, s32, s32);
extern void FlushCache(s32);
extern void sceGsExecLoadImage(Image *, u8 *);
extern void sceGsSyncPath(s32, s32);
extern Image dbgCursorLoadImage;
extern Image dbgCursorClutLoadImage;
extern u8 dbgCursorImage[];
extern u8 dbgCursorClut[];
extern s32 dbgCursorTbp;
extern s32 dbgCursorCbp;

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

extern s32 dbgCursorPacket;
extern s32 dbgCursorDraw(s32, s32, s32);

void dbgCursorPut(s32 a, s32 b) {
    dbgCursorPacket = dbgCursorDraw(dbgCursorPacket, a, b);
}

/* G: 8 */

typedef struct  {
    u8 unk0;
    u8 ready;
    u8 buttons;
    s8 dx;
    s8 dy;
} Report;
typedef struct  {
    s16 x;
    s16 y;
    u16 buttons;
    u16 unk6;
    u16 pressed;
    u16 previous;
    u16 moved;
} Mouse;
extern Report dbgMouseReport;
extern s32 dbgMouseButtons;
extern s32 dbgMouseButtonsPrev;
extern s32 dbgMouseButtonsDown;
extern s32 dbgPointerMaxX;
extern s32 dbgPointerMaxY;
extern Mouse dbgPointer;
extern s32 func_0025F658(Report *);

void dbgPointerRead(void) {
    s32 pressed = 0;
    s32 buttons;
    while (func_0025F658(&dbgMouseReport), dbgMouseReport.ready != 0) {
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
    dbgPointer.buttons = dbgMouseButtons;
    dbgPointer.previous = dbgMouseButtons;
}
