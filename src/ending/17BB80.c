#include "common.h"
#include "sound_slots.h"

extern SoundWork endingSndManager;
s32 SoundAllocSlot(void) {
    s32 i;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        if (endingSndManager.slots[i].used == 0) {
            endingSndManager.slots[i].used = 1;
            return i;
        }
    }
    return -1;
}
