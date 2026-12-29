#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork titleSndManager;

void func_001845C0(void) {
    SoundSlot *slot;
    s32 i;
    SoundStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                mSdStop(i);
            }
        }
        titleSndManager.slots[i].used = 0;
        /* matching quirk: the slot's address computed by hand */
        slot = (SoundSlot *)(i * 8 + (s32)titleSndManager.slots);
        slot->flags = 0;
        slot->sound = 0;
    }
}
