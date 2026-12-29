#include "common.h"

extern s32 fxHitSlots;

void FxHitInit(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v1 = 0xB;
    var_v0 = &fxHitSlots;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 11;
    } while (var_v1 >= 0);
}
