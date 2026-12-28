#include "common.h"
#include "field_msg.h"
#include "battle.h"

extern SndManager gSndManager;

void SndFree(s32 handle) {
    SndSlot *slot;
    SndSlot *entry;

    if (handle >= 0 && handle < gSndManager.slotCount) {
        slot = &gSndManager.slots[handle];
        if (slot->used != 0) {
            slot->used = 0;
            entry = (SndSlot *)(handle * 8 + (s32)gSndManager.slots);
            entry->flags = 0;
            entry->sound = 0;
            mSdStop(handle);
        }
    }
}
