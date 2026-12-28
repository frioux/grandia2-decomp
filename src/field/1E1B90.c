#include "common.h"

extern void *D_00238EF8;

void EvtAreaFindByIdNoResult(s32 arg0) {
    s32 temp_a2;
    s32 var_a1;
    void *var_v1;

    temp_a2 = *(s32 *)((u8 *)(D_00238EF8) + 0);
    var_a1 = 0;
    if (temp_a2 > 0) {
        var_v1 = *(void **)((u8 *)(D_00238EF8) + 4);
loop_2:
        var_a1 += 1;
        if (*(s16 *)((u8 *)(var_v1) + 2) != arg0) {
            var_v1 += 0x70;
            if (var_a1 < temp_a2) {
                goto loop_2;
            }
        }
    }
}
