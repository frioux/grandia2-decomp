#include "common.h"
#include "sound_slots.h"
#include "slots.h"

extern SoundWork endingSndManager;

s32 SoundGetStreamSound(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        if (endingSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) != -3 && status.kind == 4) {
                return endingSndManager.slots[i].sound;
            }
        }
    }
}

s32 SoundGetStreamSlot(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        if (endingSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) != -3 && status.kind == 4) {
                return i;
            }
        }
    }
    return -1;
}
