#include "common.h"

extern s32 *gMovingWindows;

void MenuMovingWindowsClear(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v1 = 7;
    var_v0 = gMovingWindows;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 10;
    } while (var_v1 >= 0);
}
