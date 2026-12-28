#include "common.h"
#include "field_msg.h"
#include "battle.h"

extern SndManager gSndManager;
extern void func_0019DE20(s32, s32, s32);

void SndFadeOutSlots(void) {
    s32 i;
    SndStatus status;
    SndSlot *slot;

    for (i = 0; i < 0x40; i++) {
        slot = &gSndManager.slots[i];
        if (slot->used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                switch (status.type) {
                case 4:
                    if (status.bank != 0xE) {
                        func_0019DE20(i, 0, 0x30);
                    }
                    break;
                case 5:
                    if (slot->used != 0) {
                        func_0019DE20(i, 0, 0x30);
                    }
                    break;
                }
            }
        }
    }
}
