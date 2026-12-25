#include "common.h"

extern s16 func_001CBB58(void);
extern s32 func_001CEE38(s32);

s32 func_0020CDE0(s32 arg0) {
    s16 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_v0;
    var_s0 = 0;
    temp_v0 = func_001CBB58();
    do {
        if (temp_v0 > 0) {
            loop_2:
            temp_v0_2 = func_001CEE38(var_s0);
            var_s0 += 1;
            if (temp_v0_2 != 0) {
                if ((*((s16 *) (((u8 *) temp_v0_2) + 2))) == arg0) {
                    return 1;
                }
                var_v0 = var_s0 < temp_v0;
                goto block_6;
            }
            var_v0 = var_s0 < temp_v0;
            block_6:
            if (var_v0 == 0) {
                return 0;
            }
            goto loop_2;
        }
    }
    while (0);
    return 0;
}
