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
extern SoundWork endingSndManager;
extern s32 D_00183224;
extern s32 D_00183228;
extern s32 D_0018322C;

void func_0017CB08(void) {
    s32 i;
    s32 found = 0;
    SoundStatus status;
    SoundSlot *slot;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        slot = &endingSndManager.slots[i];
        if (slot->used != 0) {
            mSdGetStatus(i, &status);
            if (status.state > 0) {
                if (status.kind == 4) {
                    if (status.bank == 0xE && found == 0) {
                        found = 1;
                        D_00183228 = i;
                        D_00183224 = slot->sound;
                        D_0018322C = (status.unk4 >> 8) - 1;
                    }
                } else if (!(endingSndManager.slots[i].unk1 & 1)) {
                    slot->used = 0;
                    slot->sound = 0;
                }
                mSdStop(i);
            }
        }
    }
    if (found == 0) {
        D_00183224 = 0;
    }
}
