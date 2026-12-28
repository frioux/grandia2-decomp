#include "common.h"

extern s8 *D_00237244;


s32 func_0019C370(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x100) {
        return 0;
    }
    return D_00237244[i * 8] == 0;
}
