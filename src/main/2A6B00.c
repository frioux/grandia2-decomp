/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _sceSifCmdChangeAddr(void *arg0, void *arg1) {
    *(s32 *)((u8 *)(arg1) + 8) = (s32) *(s32 *)((u8 *)(arg0) + 0x10);
}
