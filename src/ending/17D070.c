#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork endingSndManager;
extern void SoundSetVolume(s32, s32, s32);

void SoundFadeOutStreams(void) {
    s32 i;
    SoundStatus status;
    SoundSlot *slot;

    for (i = 0; i < 0x40; i++) {
        slot = &endingSndManager.slots[i];
        if (slot->used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                switch (status.kind) {
                case 4:
                    if (status.bank != 0xE) {
                        SoundSetVolume(i, 0, 0x30);
                    }
                    break;
                case 5:
                    if (slot->used != 0) {
                        SoundSetVolume(i, 0, 0x30);
                    }
                    break;
                }
            }
        }
    }
}
