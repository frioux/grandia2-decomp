#include "common.h"
#include "battle.h"

typedef struct {
    s8 used;
    u8 unk1;
    s16 sound;
    u8 state;
    u8 unk5;
    s16 unk6;
} SoundSlot;
typedef struct {
    s8 state;
    s8 kind;
    s8 bank;
    u8 unk3;
    s32 unk4;
} SoundStatus;
typedef struct {
    s32 voiceCount;
    u8 *voices;
    s32 slotCount;
    SoundSlot *slots;
} SoundWork;
extern SoundWork titleSndManager;

void func_00184558(s32 handle) {
    SoundSlot *slot;
    SoundSlot *entry;

    if (handle >= 0 && handle < titleSndManager.slotCount) {
        slot = &titleSndManager.slots[handle];
        if (slot->used != 0) {
            slot->used = 0;
            entry = (SoundSlot *)(handle * 8 + (s32)titleSndManager.slots);
            entry->unk1 = 0;
            entry->sound = 0;
            mSdStop(handle);
        }
    }
}
