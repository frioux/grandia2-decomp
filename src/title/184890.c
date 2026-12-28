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

void func_00184890(void) {
    SoundSlot *slot;
    s32 i;
    SoundStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            mSdGetStatus(i, &status);
            if (status.state > 0) {
                if (status.bank == 0xE) {
                    continue;
                }
                mSdStop(i);
            }
        } else {
            if (mSdGetStatus(i, &status) != -3) {
                mSdStop(i);
            }
        }
        titleSndManager.slots[i].used = 0;
        slot = (SoundSlot *)(i * 8 + (s32)titleSndManager.slots);
        slot->sound = 0;
        slot->unk1 = 0;
    }
}
