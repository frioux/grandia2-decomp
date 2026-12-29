#include "common.h"
#include "battle.h"
#include "snd_manager.h"

typedef struct {
    s8 state;
    s8 kind;
    s8 bank;
    u8 unk3;
    s32 unk4;
} SoundStatus;
extern SoundWork endingSndManager;
extern s32 gSavedStream;
extern s32 gSavedStreamSlot;
extern s32 D_0018322C;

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
                        D_0018322C = (status.unk4 >> 8) - 1;
                    }
                } else if (!(endingSndManager.slots[i].unk1 & 1)) {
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
