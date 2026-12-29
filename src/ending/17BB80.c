#include "common.h"
#include "snd_manager.h"

typedef struct {
    s8 state;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} SoundStatus;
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
