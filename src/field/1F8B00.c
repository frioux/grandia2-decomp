#include "common.h"
#include "slots.h"

extern s32 func_001F9C10;

void func_001F8B00(void) {
    (*(s32 (**)(s32 *))njSetVSyncFunctionSlot)(&func_001F9C10);
}
