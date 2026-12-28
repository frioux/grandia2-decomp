#include "common.h"
#include "field_msg.h"
#include "battle.h"

extern SndManager D_00237238;

void func_0019DFD0(void) {
    SndSlot *slot;
    s32 i;
    SndStatus status;

    for (i = 0; i < D_00237238.slotCount; i++) {
        if (D_00237238.slots[i].used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                mSdStop(i);
            }
        }
        D_00237238.slots[i].used = 0;
        slot = (SndSlot *)(i * 8 + (s32)D_00237238.slots);
        slot->flags = 0;
        slot->sound = 0;
    }
}
