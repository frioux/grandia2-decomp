#include "common.h"
#include "field_msg.h"

extern s8 *gSndSlots; /* gSndManager.slots, 8 bytes each */

s32 SndSlotIsFree(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x100) {
        return 0;
    }
    return gSndSlots[i * sizeof(SndSlot)] == 0;
}
