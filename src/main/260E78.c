#include "common.h"

extern s32 D_00420B04;
extern volatile s32 D_00420B10[];
extern s32 D_00820B9C;

void func_00260E78(void) {
    if ((D_00420B04 != (-1)) && (D_00420B10[D_00420B04] == 2)) {
        D_00420B10[D_00420B04] = 3;
        D_00820B9C = -1;
        D_00420B10[D_00420B04] = 4;
        do { D_00420B04 = -1; } while (0); /* a plain store gets the registers the other way round */
    }
}
