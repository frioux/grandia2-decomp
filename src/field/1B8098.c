#include "common.h"

/* the menu's window tiles, 40 to a row */
extern s16 *D_002378B4;

void func_001B8098(s32 left, s32 top, s32 right, s32 bottom) {
    s32 x;
    s32 y;

    for (y = top; y <= bottom; y++) {
        s32 row = y * 40;

        for (x = left; x <= right; x++) {
            D_002378B4[row + x] = 0;
        }
    }
}
