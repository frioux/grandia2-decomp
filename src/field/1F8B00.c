#include "common.h"
#include "slots.h"

extern s32 FieldVSyncHandler;

void FieldVSyncInstall(void) {
    (*(s32 (**)(s32 *))njSetVSyncFunctionSlot)(&FieldVSyncHandler);
}
