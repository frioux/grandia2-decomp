#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork D_0017FBC0;

void func_0017C9D8(s32 handle) {
    SoundSlot *slot;
    SoundSlot *entry;

    if (handle >= 0 && handle < D_0017FBC0.slotCount) {
        slot = &D_0017FBC0.slots[handle];
        if (slot->used != 0) {
            slot->used = 0;
            /* matching quirk: the slot's address computed by hand */
            entry = (SoundSlot *)(handle * 8 + (s32)D_0017FBC0.slots);
            entry->flags = 0;
            entry->sound = 0;
            mSdStop(handle);
        }
    }
}
