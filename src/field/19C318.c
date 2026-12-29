#include "common.h"
#include "field_msg.h"

extern SndManager gSndManager;
s32 SndSlotAlloc(void) {
    s32 i;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used == 0) {
            gSndManager.slots[i].used = 1;
            return i;
        }
    }
    return -1;
}
