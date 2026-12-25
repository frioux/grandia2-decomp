#include "common.h"

extern s32 D_0023B290;
extern s32 D_0023B2A8;

s32 *func_00225B00(void) {
    if (D_0023B290 == 1) {
        return &D_0023B2A8;
    }
    return 0;
}
