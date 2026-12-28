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
