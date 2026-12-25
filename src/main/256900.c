#include "common.h"

extern void func_00277650();
extern u32 D_0040A72C;

void func_00256900(void) {
}

void func_00256908(void) {
}

void func_00256910(void) {
    if (D_0040A72C != 0xFFFFFFFF) {
        func_00277650();
        D_0040A72C = 0xFFFFFFFF;
    }
}
