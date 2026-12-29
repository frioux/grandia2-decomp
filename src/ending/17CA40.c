#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork endingSndManager;

void SoundStopAll(void) {
    SoundSlot *slot;
    s32 i;
    SoundStatus status;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        if (endingSndManager.slots[i].used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                mSdStop(i);
            }
        }
        endingSndManager.slots[i].used = 0;
        /* matching quirk: the slot's address computed by hand */
        slot = (SoundSlot *)(i * 8 + (s32)endingSndManager.slots);
        slot->flags = 0;
        slot->sound = 0;
    }
}
