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
extern void func_0017C898(s32, s32, s32);

void SoundFadeOutStreams(void) {
    s32 i;
    SoundStatus status;
    SoundSlot *slot;

    for (i = 0; i < 0x40; i++) {
        slot = &endingSndManager.slots[i];
        if (slot->used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                switch (status.kind) {
                case 4:
                    if (status.bank != 0xE) {
                        func_0017C898(i, 0, 0x30);
                    }
                    break;
                case 5:
                    if (slot->used != 0) {
                        func_0017C898(i, 0, 0x30);
                    }
                    break;
                }
            }
        }
    }
}
