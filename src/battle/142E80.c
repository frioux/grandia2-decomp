#include "common.h"
#include "battle.h"

extern s32 *gMessage;

void MessageClose(void) {
    if (gMessage != 0) {
        *gMessage = 0x20;
    }
}
