#include "common.h"
#include "battle.h"

extern s32 *D_001703F8;

void func_00141680(void) {
    if (D_001703F8 != 0) {
        *D_001703F8 = 0x20;
    }
}
