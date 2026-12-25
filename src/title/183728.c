#include "common.h"

extern s8 *D_0018C9BC;

s32 func_00183728(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x100) {
        return 0;
    }
    return D_0018C9BC[i * 8] == 0;
}
