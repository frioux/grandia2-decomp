#include "common.h"

extern s32 (*D_0040A300)();
extern s32 (*D_0040A304)();

s32 func_00254C10(void) {
    return 0;
}

void func_00254C18(void) {
}

s32 func_00254C20(void) {
    if (D_0040A300 != 0) {
        D_0040A300();
        return 0;
    }
    return 1;
}

s32 func_00254C58(void) {
    if (D_0040A304 != 0) {
        D_0040A304();
        return 0;
    }
    return 1;
}
