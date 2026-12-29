#include "common.h"

extern s32 dbgFontTbp;
extern s32 dbgFontCbp;
extern void dbgFontLoad(void);
/* G: 8 */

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
