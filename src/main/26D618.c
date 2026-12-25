#include "common.h"

s32 func_0026D618(s32 arg0, s32 arg1) {
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_t0;

    var_a2 = 0;
    var_a3 = 1;
    var_t0 = 0;
    do {
        temp_v1 = (s32) (arg0 & var_a3) >> var_a2;
        var_a3 *= 4;
        var_a2 += 1;
        var_t0 += temp_v1;
    } while (var_a2 < 0xA);
    var_a2_2 = 1;
    var_a3_2 = 2;
    var_a1 = 0;
    do {
        temp_v1_2 = (s32) (arg0 & var_a3_2) >> var_a2_2;
        var_a3_2 *= 4;
        var_a2_2 += 1;
        var_a1 += temp_v1_2;
    } while (var_a2_2 < 0xA);
    return (var_t0 * arg1) + var_a1;
}
