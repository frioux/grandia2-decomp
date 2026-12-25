#include "common.h"

extern u8 D_0023A3F8;

void func_00207E68(s32 arg0) {
    *(s32 *)((u8 *)((&D_0023A3F8 + (D_0023A3F8 * 4))) + 4) = arg0;
    D_0023A3F8 += 1;
}
