/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 func_002A5000(s32, s32, s32);
extern s32 D_00401AD8;

s32 func_002A45B8(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;
    s32 temp_v0_2;
    D_00401AD8 = 0;
    temp_v0 = func_002A5000(arg1, arg2, arg3);
    if (temp_v0 == (-1)) {
        temp_v0_2 = D_00401AD8;
        if (temp_v0_2 != 0) {
            *arg0 = temp_v0_2;
        }
    }
    return temp_v0;
}
