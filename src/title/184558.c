#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork titleSndManager;

void func_00184558(s32 handle) {
    SoundSlot *slot;
    SoundSlot *entry;

    if (handle >= 0 && handle < titleSndManager.slotCount) {
        slot = &titleSndManager.slots[handle];
        if (slot->used != 0) {
            slot->used = 0;
            /* matching quirk: the slot's address computed by hand */
            entry = (SoundSlot *)(handle * 8 + (s32)titleSndManager.slots);
            entry->flags = 0;
            entry->sound = 0;
            mSdStop(handle);
        }
    }
}
