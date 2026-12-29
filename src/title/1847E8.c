#include "common.h"
#include "sound_slots.h"
#include "slots.h"

extern SoundWork titleSndManager;

void SoundStopDriver(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) != -3) {
                (*(s32 (**)(s32))sdStopSlot)(i);
            }
        }
    }
}
