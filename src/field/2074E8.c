#include "common.h"

extern u16 gMsgState;

s32 MsgBlocksPlay(void) {
    if (gMsgState == 0xFFFF) {
        return 0;
    }
    return (gMsgState & 0xF000) != 0xE000;
}
