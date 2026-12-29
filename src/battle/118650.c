#include "common.h"

extern s32 btlUnitSpheresValid;

void BtlUnitSpheresClear(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v1 = 0xB;
    var_v0 = &btlUnitSpheresValid;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 >= 0);
}
