#include "common.h"

/* the menu's window tiles, 40 to a row */
extern s16 *D_002378B4;

void func_001B7F98(s32 left, s32 top, s32 right, s32 bottom) {
    s32 x;
    s32 y;
    s32 tile;

    for (y = top; y <= bottom; y++) {
        for (x = left; x <= right; x++) {
            if (x == left) {
                if (y == top) {
                    tile = 1;
                } else if (y != bottom) {
                    tile = y == top + 1 ? 0x1C : 0xD;
                } else {
                    tile = 0xB;
                }
            } else if (x == right) {
                if (y == top) {
                    tile = 2;
                } else if (y != bottom) {
                    tile = y == top + 1 ? 0x1D : 0xE;
                } else {
                    tile = 0xC;
                }
            } else if (y == top) {
                tile = 5;
            } else {
                tile = y != bottom ? 0 : 0xF;
            }
            if (tile == 0) {
                tile = 0x60;
            }
            D_002378B4[y * 40 + x] = tile;
        }
    }
}
