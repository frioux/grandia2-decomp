#include "common.h"

extern s32 D_16CC98;
extern s32 D_16D298;

void func_0011BA20(s32 arg0) {
    s32 *temp_a1;
    s32 *var_v1;
    s32 var_v0;
    temp_a1 = (s32 *) ((arg0 * 4) + ((u8 *) (&D_16D298)));
    if ((*temp_a1) > 0) {
        *temp_a1 = 0;
        var_v1 = (s32 *) ((arg0 << 7) + ((u8 *) (&D_16CC98)));
        var_v0 = 0xF;
        do {
            *var_v1 = 0;
            var_v0 -= 1;
            var_v1 += 1;
        }
        while (var_v0 >= 0);
    }
}
