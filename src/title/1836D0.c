#include "common.h"
#include "sound_slots.h"

extern SoundWork titleSndManager;
s32 SoundAllocSlot(void) {
    s32 i;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used == 0) {
            titleSndManager.slots[i].used = 1;
            return i;
        }
    }
    return -1;
}
