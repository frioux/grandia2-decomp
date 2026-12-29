#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork D_0017FBC0;
extern s32 D_00183224;
extern s32 D_00183228;
extern s32 D_0018322C;

void func_0017CB08(void) {
    s32 i;
    s32 found = 0;
    SoundStatus status;
    SoundSlot *slot;

    for (i = 0; i < D_0017FBC0.slotCount; i++) {
        slot = &D_0017FBC0.slots[i];
        if (slot->used != 0) {
            mSdGetStatus(i, &status);
            if (status.state > 0) {
                if (status.kind == 4) {
                    if (status.bank == 0xE && found == 0) {
                        found = 1;
                        D_00183228 = i;
                        D_00183224 = slot->sound;
                        D_0018322C = (status.position >> 8) - 1;
                    }
                } else if (!(D_0017FBC0.slots[i].flags & 1)) {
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
