#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork D_0018C9B0;

void func_001845C0(void) {
    SoundSlot *slot;
    s32 i;
    SoundStatus status;

    for (i = 0; i < D_0018C9B0.slotCount; i++) {
        if (D_0018C9B0.slots[i].used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                mSdStop(i);
            }
        }
        D_0018C9B0.slots[i].used = 0;
        /* matching quirk: the slot's address computed by hand */
        slot = (SoundSlot *)(i * 8 + (s32)D_0018C9B0.slots);
        slot->flags = 0;
        slot->sound = 0;
    }
}
