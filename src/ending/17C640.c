#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork D_0017FBC0;

extern s32 func_0017C5B0(s32, s32);
extern s32 func_0017BB80(void);

s32 func_0017C640(s32 sound) {
    s32 i;
    SoundSlot *slot;
    SoundStatus status;

    for (i = 0; i < D_0017FBC0.slotCount; i++) {
        slot = &D_0017FBC0.slots[i];
        if (slot->used != 0 && slot->sound == sound) {
            /* matching quirk */
            do {
                if (slot->flags & 1) {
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
