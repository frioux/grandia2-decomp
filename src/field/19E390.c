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
extern SoundWork gSndManager;

s32 func_0019E390(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))sdGetStatusSlot)(i, &status) != -3 && (s8)status.unk1 == 4) {
                return gSndManager.slots[i].sound;
            }
        }
    }
}
