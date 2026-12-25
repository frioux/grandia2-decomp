#include "common.h"

extern void func_00264568(s32, s32);
extern s32 D_00BB5C10;
extern s32 D_BB5760;

void func_002656E0(void) {
    s32 *var_s1;
    s32 temp_a0;
    s32 var_s0;

    var_s1 = &D_BB5760;
    var_s0 = 0;
    if (D_00BB5C10 > 0) {
        do {
            temp_a0 = *var_s1;
            var_s0 += 1;
            var_s1 += 1;
            func_00264568(temp_a0, 1);
        } while (var_s0 < D_00BB5C10);
    }
}
