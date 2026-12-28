#include "common.h"

/* the menu's window tiles, 40 to a row */
extern s16 *evtMsgTileGrid;
extern void EvtMsgTilePut(s32 x, s32 y, s32 kind);

void EvtMsgTileRectClear(s32 left, s32 top, s32 right, s32 bottom) {
    s32 x;
    s32 y;

    for (y = top; y <= bottom; y++) {
        s32 row = y * 40;

        for (x = left; x <= right; x++) {
            evtMsgTileGrid[row + x] = 0;
        }
    }
}

/* a window frame: corners 1, 2, 5, 6, edges 3, 4, 7 and fill 8 */
void EvtMsgTileFrame(s32 left, s32 top, s32 right, s32 bottom) {
    s32 x;
    s32 y;
    s32 kind;

    for (y = top; y <= bottom; y++) {
        for (x = left; x <= right; x++) {
            if (x == left) {
                if (y == top) {
                    kind = 1;
                } else {
                    kind = 5;
                    if (y == bottom) {
                        kind = 3;
                    }
                }
            } else if (x == right) {
                if (y == top) {
                    kind = 2;
                } else {
                    kind = 6;
                    if (y == bottom) {
                        kind = 4;
                    }
                }
            } else {
                kind = y == top;
                if (kind) {
                    kind = 7;
                } else {
                    kind = y != bottom ? 0 : 8;
                }
            }
            EvtMsgTilePut(x, y, kind);
        }
    }
}
