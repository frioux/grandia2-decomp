#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork endingSndManager;

void SoundStopSlot(s32 handle) {
    SoundSlot *slot;
    SoundSlot *entry;

    if (handle >= 0 && handle < endingSndManager.slotCount) {
        slot = &endingSndManager.slots[handle];
        if (slot->used != 0) {
            slot->used = 0;
            /* matching quirk: the slot's address computed by hand */
            entry = (SoundSlot *)(handle * 8 + (s32)endingSndManager.slots);
            entry->flags = 0;
            entry->sound = 0;
            mSdStop(handle);
        }
    }
}
