#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork titleSndManager;
extern s32 D_0018F0FC;
extern s32 D_0018F100;
extern s32 D_0018F104;

void func_00184688(void) {
    s32 i;
    s32 found = 0;
    SoundStatus status;
    SoundSlot *slot;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        slot = &titleSndManager.slots[i];
        if (slot->used != 0) {
            mSdGetStatus(i, &status);
            if (status.state > 0) {
                if (status.kind == 4) {
                    if (status.bank == 0xE && found == 0) {
                        found = 1;
                        D_0018F100 = i;
                        D_0018F0FC = slot->sound;
                        D_0018F104 = (status.position >> 8) - 1;
                    }
                } else if (!(titleSndManager.slots[i].flags & 1)) {
                    slot->used = 0;
                    slot->sound = 0;
                }
                mSdStop(i);
            }
        }
    }
    if (found == 0) {
        D_0018F0FC = 0;
    }
}
