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

extern s32 func_0017C5B0(s32, s32);
extern s32 func_0017BB80(void);

s32 func_0017C640(s32 sound) {
    s32 i;
    SoundSlot *slot;
    SoundStatus status;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        slot = &endingSndManager.slots[i];
        if (slot->used != 0 && slot->sound == sound) {
            do {
                if (slot->unk1 & 1) {
                    if (mSdGetStatus(i, &status) != -3) {
                        return i;
                    }
                    func_0017C5B0(i, sound);
                    return i;
                }
                mSdGetStatus(i, &status);
                if (status.kind == 4) {
                    return i;
                }
            } while (0);
        }
    }
    func_0017C5B0(func_0017BB80(), sound);
}
