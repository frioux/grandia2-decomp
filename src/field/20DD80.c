#include "common.h"

extern s32 *D_00239ED4;

s32 func_0020DD80(s32 arg0) {
    u8 *new_var;
    if (arg0 < 0) {
        return 0;
    }
    if (arg0 < (*D_00239ED4)) {
        return *((s32 *) ((new_var = (u8 *) (&D_00239ED4[arg0])) + 4));
    }
    return 0;
}
