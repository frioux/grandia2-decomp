/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

s32 sceSifCheckStatRpc(void *arg0) {
    void *temp_a1;

    temp_a1 = *(void **)((u8 *)(arg0) + 0);
    if ((temp_a1 == 0) || (*(s32 *)((u8 *)(arg0) + 4) != *(s32 *)((u8 *)(temp_a1) + 0x18)) || !(*(s32 *)((u8 *)(temp_a1) + 0x10) & 1)) {
        return 0;
    }
    return 1;
}
