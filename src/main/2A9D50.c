#include "common.h"

s32 func_002A4E90(s32, void *);
s32 func_002A9D50(s32 arg0, s32 arg1, u16 arg2) {
    s32 buf[3];
    buf[0] = arg0;
    buf[1] = arg1;
    buf[2] = arg2;
    return func_002A4E90(-6, buf);
}
