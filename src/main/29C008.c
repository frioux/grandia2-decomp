#include "common.h"

extern s32 func_002A50B8(s32);
extern s32 D_00401AD8;

s32 func_0029C008(s32 *arg0, s32 arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    D_00401AD8 = 0;
    temp_v0 = func_002A50B8(arg1);
    if (temp_v0 == 0xFFFFFFFF) {
        temp_v0_2 = D_00401AD8;
        if (temp_v0_2 != 0) {
            *arg0 = temp_v0_2;
        }
    }
    return temp_v0;
}
