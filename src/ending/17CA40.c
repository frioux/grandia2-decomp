#include "common.h"
#include "battle.h"
#include "snd_manager.h"

typedef struct {
    s8 state;
    s8 kind;
    s8 bank;
    u8 unk3;
    s32 unk4;
} SoundStatus;
extern SoundWork endingSndManager;

void func_0017CA40(void) {
    SoundSlot *slot;
    s32 i;
    SoundStatus status;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        if (endingSndManager.slots[i].used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                mSdStop(i);
            }
        }
        endingSndManager.slots[i].used = 0;
        slot = (SoundSlot *)(i * 8 + (s32)endingSndManager.slots);
        slot->unk1 = 0;
        slot->sound = 0;
    }
}
