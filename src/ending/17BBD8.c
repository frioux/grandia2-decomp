#include "common.h"

extern s8 *D_0017FBCC;

s32 func_0017BBD8(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x100) {
        return 0;
    }
    return D_0017FBCC[i * 8] == 0;
}
