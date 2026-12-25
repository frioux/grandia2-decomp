#include "common.h"

s32 func_001FD648(s32 arg0, s8 *arg1) {
    s32 temp_v0;
    s32 var_a2;
    s32 var_a3;
    s8 *var_a1;
    var_a1 = arg1;
    var_a3 = 0xC;
    var_a2 = 3;
    do {
        temp_v0 = (arg0 >> var_a3) & 0xF;
        if (temp_v0 >= 0xA) {
            temp_v0 = temp_v0 + 0x37;
        } else {
            temp_v0 = temp_v0 + 0x30;
        }
        *var_a1 = temp_v0;
        do {
            var_a1 += 1;
            var_a2 -= 1;
            var_a3 -= 4;
        }
        while (0);
    }
    while (var_a2 >= 0);
    *var_a1 = 0;
    return 1;
}
