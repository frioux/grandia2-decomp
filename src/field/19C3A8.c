#include "common.h"
#include "field_msg.h"
#include "slots.h"


extern SndManager gSndManager;


/* refreshes every sound slot from the driver and frees those that have ended */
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
        slot->bank = status.bank;
        slot->position = 0;
        if (status.position > 0) {
            slot->position = (status.position >> 8) - 1;
        }
    }
}
