#include "common.h"
#include "field_msg.h"
#include "battle.h"

extern SndManager D_00237238;

void SndFree(s32 handle) {
    SndSlot *slot;
    SndSlot *entry;

    if (handle >= 0 && handle < D_00237238.slotCount) {
        slot = &D_00237238.slots[handle];
        if (slot->used != 0) {
            slot->used = 0;
            entry = (SndSlot *)(handle * 8 + (s32)D_00237238.slots);
            entry->flags = 0;
            entry->sound = 0;
            mSdStop(handle);
        }
    }
}
