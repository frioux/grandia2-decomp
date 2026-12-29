#include "common.h"

extern void FxTraceUnitUpdate(s32, s32 *);
extern void PointTrailsUpdate();
extern s32 btlUnits;
extern s32 fxUnitTraces;

void FxTraceUpdate(void) {
    s32 *var_s0;
    s32 *var_s2;
    s32 temp_a0;
    s32 var_s1;

    var_s2 = &fxUnitTraces;
    var_s1 = 0xB;
    var_s0 = &btlUnits;
    do {
        if (*(s32 *)((u8 *)(var_s0) + 0x48) >= 2) {
            temp_a0 = *var_s2;
            if (temp_a0 != 0) {
                FxTraceUnitUpdate(temp_a0, var_s0);
            }
        }
        var_s1 -= 1;
        var_s2 += 1;
        var_s0 += 149;
    } while (var_s1 >= 0);
    PointTrailsUpdate();
}
