#include "common.h"
#include "btl_slots.h"


void BtlMod10BCommand(s32 a0, s32 a1) {
    goto L8;
    L8:;
    ActionSetHandler(a0, a1);
}
