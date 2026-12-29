#include "common.h"

void thPolygonEntriesSortPass(s32 arg0, s32 arg1) {
    s32 var_a1;
    void *temp_a0;
    void *temp_v1;
    void *var_v0;

    var_a1 = arg1;
    if (var_a1 >= 0) {
        var_v0 = (var_a1 * 4) + arg0;
        do {
            temp_a0 = (*(void **)((u8 *)(var_v0) + 0));
            temp_v1 = (*(void **)((u8 *)(var_v0) + 4));
            var_a1 -= 1;
            if ((*(f32 *)((u8 *)(temp_v1) + 0x1C)) < (*(f32 *)((u8 *)(temp_a0) + 0x1C))) {
                (*(void **)((u8 *)(var_v0) + 0)) = temp_v1;
                (*(void **)((u8 *)(var_v0) + 4)) = temp_a0;
            }
            var_v0 -= 4;
        } while (var_a1 >= 0);
    }
}
