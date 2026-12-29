#include "common.h"
#include "slots.h"
#include "snd_manager.h"

extern s8 *D_0017FBCC;
typedef struct {
    s8 state;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} SoundStatus;
extern SoundWork endingSndManager;

s32 SoundIsSlotFree(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x100) {
        return 0;
    }
    return D_0017FBCC[i * 8] == 0;
}

void SoundUpdateSlots(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        SoundSlot *slot = &endingSndManager.slots[i];

        if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) == 0 && status.state == 0 && !(slot->unk1 & 1)) {
            slot->used = 0;
            slot->sound = 0;
        }
        slot->state = status.state;
        slot->unk5 = status.unk2;
        slot->unk6 = 0;
        if (status.unk4 > 0) {
            slot->unk6 = (status.unk4 >> 8) - 1;
        }
    }
}
