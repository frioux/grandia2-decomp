#include "common.h"
#include "battle.h"

extern s32 *D_00170400;

void func_00142E80(void) {
    if (D_00170400 != 0) {
        *D_00170400 = 0x20;
    }
}
