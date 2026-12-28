#include "common.h"

extern s32 D_004018FC;
extern s32 D_00401900;
extern void func_00290110(void);
/* G: 8 */

void func_002902D8(s32 a, s32 b) {
    D_004018FC = a;
    D_00401900 = b;
    func_00290110();
}

s32 func_002902E8(s32 x, s32 y, u32 w, u32 h, s32 px, s32 py) {
    w += x;
    h += y;
    if (px >= x && px < w && py >= y && py < h) {
        return 1;
    }
    return 0;
}
