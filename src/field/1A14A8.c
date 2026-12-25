#include "common.h"

extern s32 D_00236E78;
extern s32 D_00236E7C;
extern s32 D_002467EC;

void func_001A14A8(s32 arg0, s32 arg1, s32 arg2, unsigned short arg3) {
    s32 var_t1;
    s16 *temp_new;
    var_t1 = D_00236E78;
    if (D_002467EC == 1) {
        var_t1 = D_00236E7C;
    }
    temp_new = (u8 *) ((var_t1 + ((arg1 * arg2) * 2)) + (arg0 * 2));
    *temp_new = arg3 & 0xFFFF;
}
