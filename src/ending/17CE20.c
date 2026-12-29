#include "common.h"
#include "slots.h"
#include "snd_manager.h"

typedef struct {
    s8 state;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} SoundStatus;
extern SoundWork endingSndManager;

s32 SoundGetStreamSound(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        if (endingSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) != -3 && (s8)status.unk1 == 4) {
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
            if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) != -3 && (s8)status.unk1 == 4) {
                return i;
            }
        }
    }
    return -1;
}
