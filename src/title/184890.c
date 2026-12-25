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
extern SoundWork D_0018C9B0;

void func_00184890(void) {
    SoundSlot *slot;
    s32 i;
    SoundStatus status;

    for (i = 0; i < D_0018C9B0.slotCount; i++) {
        if (D_0018C9B0.slots[i].used != 0) {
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
        D_0018C9B0.slots[i].used = 0;
        slot = (SoundSlot *)(i * 8 + (s32)D_0018C9B0.slots);
        slot->sound = 0;
        slot->unk1 = 0;
    }
}
