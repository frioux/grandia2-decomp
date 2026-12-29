#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork D_0017FBC0;
extern void func_0017C898(s32, s32, s32);

void func_0017D070(void) {
    s32 i;
    SoundStatus status;
    SoundSlot *slot;

    for (i = 0; i < 0x40; i++) {
        slot = &D_0017FBC0.slots[i];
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
