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

void func_0019DFD0(void) {
    SoundSlot *slot;
    s32 i;
    SoundStatus status;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                mSdStop(i);
            }
        }
        gSndManager.slots[i].used = 0;
        slot = (SoundSlot *)(i * 8 + (s32)gSndManager.slots);
        slot->unk1 = 0;
        slot->sound = 0;
    }
}
