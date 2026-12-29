#include "common.h"
#include "sound_slots.h"
#include "slots.h"

extern s8 *D_0018C9BC;
extern SoundWork titleSndManager;

s32 SoundIsSlotFree(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x100) {
        return 0;
    }
    return D_0018C9BC[i * 8] == 0;
}

void SoundUpdateSlots(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        SoundSlot *slot = &titleSndManager.slots[i];

        if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) == 0 && status.state == 0 && !(slot->flags & 1)) {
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
