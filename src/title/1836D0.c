#include "common.h"
#include "snd_manager.h"

typedef struct {
    s8 state;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} SoundStatus;
extern SoundWork titleSndManager;
s32 func_001836D0(void) {
    s32 i;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used == 0) {
            titleSndManager.slots[i].used = 1;
            return i;
        }
    }
    return -1;
}
