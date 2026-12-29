#include "common.h"
#include "sound_slots.h"

extern SoundWork D_0017FBC0;
s32 func_0017BB80(void) {
    s32 i;

    for (i = 0; i < D_0017FBC0.slotCount; i++) {
        if (D_0017FBC0.slots[i].used == 0) {
            D_0017FBC0.slots[i].used = 1;
            return i;
        }
    }
    return -1;
}
