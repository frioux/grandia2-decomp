#include "common.h"

extern void func_00264228(s32 *, s32);
extern void func_00264568(s32 *, s32);
extern s32 *D_BB34F0;
extern s32 D_00BB47B0;

void func_00265658(void) {
    s32 **var_s1;
    s32 *temp_a0;
    s32 var_s0;
    var_s1 = &D_BB34F0;
    var_s0 = 0;
    if (D_00BB47B0 > 0) {
        do {
            temp_a0 = *var_s1;
            if ((*temp_a0) & 8) {
                func_00264228(temp_a0, 0);
            } else {
                func_00264568(temp_a0, 0);
            }
            var_s0 += 1;
            var_s1 += 0x1;
        }
        while (var_s0 < D_00BB47B0);
    }
}
