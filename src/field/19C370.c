#include "common.h"
#include "field_msg.h"

extern s8 *D_00237244; /* gSndManager.slots, 8 bytes each */

s32 SndSlotIsFree(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x100) {
        return 0;
    }
    return D_00237244[i * sizeof(SndSlot)] == 0;
}
