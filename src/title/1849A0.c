#include "common.h"
#include "sound_slots.h"
#include "slots.h"

extern SoundWork titleSndManager;

s32 SoundGetStreamSound(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) != -3 && status.kind == 4) {
                return titleSndManager.slots[i].sound;
            }
        }
    }
}

s32 SoundGetStreamSlot(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) != -3 && status.kind == 4) {
                return i;
            }
        }
    }
    return -1;
}
