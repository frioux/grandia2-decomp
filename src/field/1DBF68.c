#include "common.h"

extern s32 *D_00238ED8;
extern s32 D_00238EDC;
extern s32 D_00238EE4;

void MapPolyGridClear(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v1 = 0x16C7;
    var_v0 = D_00238ED8;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 >= 0);
    D_00238EE4 = D_00238EDC;
}
