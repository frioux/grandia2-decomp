#include "common.h"
#include "sound_slots.h"

extern SoundWork D_0018C9B0;

s32 func_001849A0(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < D_0018C9B0.slotCount; i++) {
        if (D_0018C9B0.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))0x10222C)(i, &status) != -3 && status.kind == 4) {
                return D_0018C9B0.slots[i].sound;
            }
        }
    }
}

s32 func_00184A60(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < D_0018C9B0.slotCount; i++) {
        if (D_0018C9B0.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))0x10222C)(i, &status) != -3 && status.kind == 4) {
                return i;
            }
        }
    }
    return -1;
}
