#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork endingSndManager;
extern s32 gSavedStream;
extern s32 gSavedStreamSlot;
extern s32 gSavedStreamPosition;

void SoundSuspend(void) {
    s32 i;
    s32 found = 0;
    SoundStatus status;
    SoundSlot *slot;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        slot = &endingSndManager.slots[i];
        if (slot->used != 0) {
            mSdGetStatus(i, &status);
            if (status.state > 0) {
                if (status.kind == 4) {
                    if (status.bank == 0xE && found == 0) {
                        found = 1;
                        gSavedStreamSlot = i;
                        gSavedStream = slot->sound;
                        gSavedStreamPosition = (status.position >> 8) - 1;
                    }
                } else if (!(endingSndManager.slots[i].flags & 1)) {
                    slot->used = 0;
                    slot->sound = 0;
                }
                mSdStop(i);
            }
        }
    }
    if (found == 0) {
        gSavedStream = 0;
    }
}
