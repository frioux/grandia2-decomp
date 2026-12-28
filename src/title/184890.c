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
