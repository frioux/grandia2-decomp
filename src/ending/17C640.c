#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork endingSndManager;

extern s32 SoundStartInSlot(s32, s32);
extern s32 SoundAllocSlot(void);

s32 SoundPlayOnce(s32 sound) {
    s32 i;
    SoundSlot *slot;
    SoundStatus status;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        slot = &endingSndManager.slots[i];
        if (slot->used != 0 && slot->sound == sound) {
            /* matching quirk */
            do {
                if (slot->flags & 1) {
                    if (mSdGetStatus(i, &status) != -3) {
                        return i;
                    }
                    SoundStartInSlot(i, sound);
                    return i;
                }
                mSdGetStatus(i, &status);
                if (status.kind == 4) {
                    return i;
                }
            } while (0);
        }
    }
    SoundStartInSlot(SoundAllocSlot(), sound);
}
