#include "common.h"
#include "slots.h"

extern s32 McEventCallback;
extern s32 McProgressCallback;

void McCallbacksInit(void) {
    mcSetCompleteCallback(&McEventCallback);
    mcSetProgressCallback(&McProgressCallback);
}
