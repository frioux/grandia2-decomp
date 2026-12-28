#include "common.h"

extern void movStop();
extern u32 D_0040A72C;

void func_00256900(void) {
}

void func_00256908(void) {
}

void func_00256910(void) {
    if (D_0040A72C != 0xFFFFFFFF) {
        movStop();
        D_0040A72C = 0xFFFFFFFF;
    }
}
