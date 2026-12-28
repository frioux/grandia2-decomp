#include "common.h"

s64 dpmul(s64, s64);
extern s64 D_00400FB0[];
s64 func_002A3BB0(s32 arg0) {
    s64 r = 0x3FF0000000000000LL;

    if (arg0 < 0x18) {
        return D_00400FB0[arg0];
    }
    while (arg0 > 0) {
        arg0--;
        r = dpmul(r, 0x4024000000000000LL);
    }
    return r;
}
