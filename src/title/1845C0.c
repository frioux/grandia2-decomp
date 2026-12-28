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
extern SoundWork titleSndManager;

void func_001845C0(void) {
    SoundSlot *slot;
    s32 i;
    SoundStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                mSdStop(i);
            }
        }
        titleSndManager.slots[i].used = 0;
        slot = (SoundSlot *)(i * 8 + (s32)titleSndManager.slots);
        slot->unk1 = 0;
        slot->sound = 0;
    }
}
