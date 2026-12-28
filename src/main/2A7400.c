/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void sceSifExitCmd();
extern s32 _sceSifRpcInitDone;

void sceSifExitRpc(void) {
    sceSifExitCmd();
    _sceSifRpcInitDone = 0;
}
