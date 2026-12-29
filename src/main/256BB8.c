#include "common.h"

extern s32 (*njVSyncCallback)();

void func_00256BB8(void) {
}

s32 njVSyncHandler(void) {
    if (njVSyncCallback != 0) {
        njVSyncCallback();
    }
    return 0;
}
