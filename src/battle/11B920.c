#include "common.h"

extern s8 D_16CC98;
extern s32 D_16D298;

void func_0011B920(s32 arg0) {
    s32 **var_a0;
    s32 *temp_v1;
    s32 *var_a1;
    s32 temp_a0;
    s32 var_a2;
    if ((*((s32 *) ((arg0 * 4) + ((u8 *) (&D_16D298))))) > 0) {
        temp_a0 = arg0 << 7;
        var_a2 = 0xF;
        var_a1 = temp_a0 + (&D_16CC98);
        var_a0 = temp_a0 + ((&D_16CC98) + 0x40);
        do {
            var_a2 -= 1;
            if ((*var_a1) != 0) {
                temp_v1 = *var_a0;
                *temp_v1 ^= 8;
            }
            var_a1 += 1;
            var_a0 += 0x1;
        }
        while (var_a2 >= 0);
    }
}
