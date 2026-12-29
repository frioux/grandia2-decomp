#include "common.h"

extern s16 *evtMsgTileGrid;

void EvtMsgTileGridClear(void) {
    s16 *var_v0;
    s32 var_v1;

    var_v1 = 0x4AF;
    var_v0 = evtMsgTileGrid;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 >= 0);
}

/* draws a window frame with a title row: corners, edges and the fill tile */
void EvtMsgTileFramePlain(s32 left, s32 top, s32 right, s32 bottom) {
    s32 x;
    s32 y;
    s32 tile;

    for (y = top; y <= bottom; y++) {
        for (x = left; x <= right; x++) {
            if (x == left) {
                if (y == top) {
                    tile = 1;
                } else {
                    tile = 0xD;
                    if (y == bottom) {
                        tile = 0xB;
                    } else if (y == top + 1) {
                        tile = 0x1C;
                    }
                }
            } else if (x == right) {
                if (y == top) {
                    tile = 2;
                } else {
                    tile = 0xE;
                    if (y == bottom) {
                        tile = 0xC;
                    } else if (y == top + 1) {
                        tile = 0x1D;
                    }
                }
            } else {
                tile = y == top;
                if (tile) {
                    do {
                        tile = 5;
                    } while (0);
                } else {
                    tile = y != bottom ? 0 : 0xF;
                }
            }
            if (tile == 0) {
                tile = 0x60;
            }
            evtMsgTileGrid[y * 40 + x] = tile;
        }
    }
}
