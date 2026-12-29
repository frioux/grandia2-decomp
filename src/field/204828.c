#include "common.h"
#include "slots.h"

extern s32 McEventCallback;
extern s32 McProgressCallback;

void McCallbacksInit(void) {
    func_002544B0(&McEventCallback);
    func_002544D0(&McProgressCallback);
}
