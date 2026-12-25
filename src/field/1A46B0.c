#include "common.h"

void func_001A46B0(s32 arg0, void *arg1) {
    s32 temp_a3;
    s32 temp_v1;
    s32 var_a0;
    s32 var_t0;
    s32 var_t1;
    void *var_a2;

    var_a0 = arg0 - 1;
    var_t1 = -1;
    if (var_a0 >= 0) {
        do {
            var_t0 = 1;
            if (var_a0 > 0) {
                var_a2 = arg1;
                do {
                    temp_a3 = *(s32 *)((u8 *)(var_a2) + 0);
                    temp_v1 = *(s32 *)((u8 *)(var_a2) + 4);
                    if (temp_v1 < temp_a3) {
                        *(s32 *)((u8 *)(var_a2) + 0) = temp_v1;
                        var_t1 = var_t0 - 1;
                        *(s32 *)((u8 *)(var_a2) + 4) = temp_a3;
                    }
                    var_t0 += 1;
                    var_a2 += 4;
                } while (var_a0 >= var_t0);
            }
            var_a0 = var_t1;
            var_t1 = -1;
        } while (var_a0 >= 0);
    }
}
