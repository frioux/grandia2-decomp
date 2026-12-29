#include "common.h"
#include "sound_slots.h"

extern SoundWork D_0018C9B0;
s32 func_001836D0(void) {
    s32 i;

    for (i = 0; i < D_0018C9B0.slotCount; i++) {
        if (D_0018C9B0.slots[i].used == 0) {
            D_0018C9B0.slots[i].used = 1;
            return i;
        }
    }
    return -1;
}
