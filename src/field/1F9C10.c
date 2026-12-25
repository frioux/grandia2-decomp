#include "common.h"

extern volatile s32 D_00239810;
extern volatile s32 D_00239814;

void func_001F9C10(void) {
    D_00239810 += 1;
    D_00239814 += 1;
}
