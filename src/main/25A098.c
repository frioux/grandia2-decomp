#include "common.h"

extern s32 func_00272F40(s32, u32);
extern void *D_002E6D18;

s32 func_0025A098(void) {
    return 0x1;
}

s32 func_0025A0A0(u32 arg0) {
    s32 var_v0;
    if (D_002E6D18) {
        var_v0 = -1;
    } else {
        var_v0 = -1;
    }
    if (D_002E6D18 != 0) {
        if (arg0 >= ((u32) (*((u32 *) (((u8 *) D_002E6D18) + 4))))) {
            return -1;
        }
        var_v0 = func_00272F40((*((s32 *) (((u8 *) D_002E6D18) + 0))) + (arg0 * 0xC), arg0);
        return var_v0;
    }
    return var_v0;
}
