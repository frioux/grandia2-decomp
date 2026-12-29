#include "common.h"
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
extern u8 dbgFontImage[];
extern u8 dbgFontClut[];
extern s32 dbgFontTbp;
extern s32 dbgFontCbp;
extern s32 dbgPacket;
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;
extern s32 dbgFontSetup(s32, s32);
extern s32 dbgFontPutChar(s32, s32, s32, s32, s32, u8);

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
