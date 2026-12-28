#include "common.h"

extern u8 D_0023B260[];

u8 *func_00221DB0(void) {
    return D_0023B260;
}

extern u8 D_0023B270[];
extern u8 D_0023B280[];

u8 *func_00221DC0(s32 arg0) {
    if (arg0 == 0) {
        return D_0023B270;
    }
    if (arg0 == 1) {
        return D_0023B280;
    }
    return 0;
}
