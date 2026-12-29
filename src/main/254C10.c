#include "common.h"

extern s32 (*mcCompleteCallback)();
extern s32 (*mcProgressCallback)();

s32 mcUnmount(void) {
    return 0;
}

void func_00254C18(void) {
}

s32 mcNotifyComplete(void) {
    if (mcCompleteCallback != 0) {
        mcCompleteCallback();
        return 0;
    }
    return 1;
}

s32 mcNotifyProgress(void) {
    if (mcProgressCallback != 0) {
        mcProgressCallback();
        return 0;
    }
    return 1;
}
