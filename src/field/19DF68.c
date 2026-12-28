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
extern SoundWork gSndManager;

void SndFree(s32 handle) {
    SoundSlot *slot;
    SoundSlot *entry;

    if (handle >= 0 && handle < gSndManager.slotCount) {
        slot = &gSndManager.slots[handle];
        if (slot->used != 0) {
            slot->used = 0;
            entry = (SoundSlot *)(handle * 8 + (s32)gSndManager.slots);
            entry->unk1 = 0;
            entry->sound = 0;
            mSdStop(handle);
        }
    }
}
