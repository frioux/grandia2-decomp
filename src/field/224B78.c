#include "common.h"

extern s16 D_0023B1FC;

s16 func_00224B78(void) {
    return D_0023B1FC;
}

s16 func_00224B88(s16 arg0) {
    if (arg0 < 0) {
        D_0023B1FC = 0;
    } else if (arg0 >= 0x100) {
        D_0023B1FC = 0xFF;
    } else {
        D_0023B1FC = arg0;
    }
    return D_0023B1FC;
}
