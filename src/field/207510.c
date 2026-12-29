#include "common.h"

extern u16 gMsgState;

s32 func_00207510(void) {
    u16 value = gMsgState;
    s32 kind;

    if (value == 0xFFFF) {
        return 0;
    }
    kind = value & 0xF000;
    if (kind != 0xE000 && kind != 0xF000) {
        return 1;
    }
    return 0;
}
