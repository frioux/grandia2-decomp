#include "common.h"
#include "slots.h"
#include "snd_manager.h"

typedef struct {
    s8 state;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} SoundStatus;
extern SoundWork titleSndManager;

s32 func_001849A0(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) != -3 && (s8)status.unk1 == 4) {
                return titleSndManager.slots[i].sound;
            }
        }
    }
}

s32 func_00184A60(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) != -3 && (s8)status.unk1 == 4) {
                return i;
            }
        }
    }
    return -1;
}
