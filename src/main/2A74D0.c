/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _rpc_free_packet(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0x18) = 0;
    *(s32 *)((u8 *)(arg0) + 0x10) = (s32) (*(s32 *)((u8 *)(arg0) + 0x10) & 0xFFFFFFFE);
}
