#include "common.h"
#include "field_msg.h"
#include "battle.h"

extern SndManager gSndManager;

void SndStopAll(void) {
    SndSlot *slot;
    s32 i;
    SndStatus status;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                mSdStop(i);
            }
        }
        gSndManager.slots[i].used = 0;
        slot = (SndSlot *)(i * 8 + (s32)gSndManager.slots);
        slot->flags = 0;
        slot->sound = 0;
    }
}
