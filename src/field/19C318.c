#include "common.h"
#include "snd_manager.h"

typedef struct {
    s8 state;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} SoundStatus;
extern SoundWork gSndManager;
s32 func_0019C318(void) {
    s32 i;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used == 0) {
            gSndManager.slots[i].used = 1;
            return i;
        }
    }
    return -1;
}
