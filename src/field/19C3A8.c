#include "common.h"
#include "field_msg.h"
#include "slots.h"


extern SndManager gSndManager;


void SndUpdateSlots(void) {
    s32 i;
    SndStatus status;

    for (i = 0; i < gSndManager.slotCount; i++) {
        SndSlot *slot = &gSndManager.slots[i];

        if ((*(s32 (**)(s32, SndStatus *))sdGetStatusSlot)(i, &status) == 0 && status.state == 0 && !(slot->flags & 1)) {
            slot->used = 0;
            slot->sound = 0;
        }
        slot->state = status.state;
        slot->unk5 = status.bank;
        slot->unk6 = 0;
        if (status.unk4 > 0) {
            slot->unk6 = (status.unk4 >> 8) - 1;
        }
    }
}
