#include "common.h"

s32 func_002A4E90(s32, s32 *);
s32 func_002A9D18(s32 arg0, s32 arg1, u16 arg2) {
    s32 buf[4];
    buf[0] = arg0;
    buf[1] = arg1;
    buf[2] = arg2;
    return func_002A4E90(-5, buf);
}
