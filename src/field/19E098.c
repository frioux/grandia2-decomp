#include "common.h"
#include "field_msg.h"
#include "battle.h"

extern SndManager gSndManager;
extern s32 gSndAmbientNumber;
extern s32 gSndAmbientHandle;
extern s32 gSndAmbientVolume;

void SndSaveAmbient(void) {
    s32 i;
    s32 found = 0;
    SndStatus status;
    SndSlot *slot;

    for (i = 0; i < gSndManager.slotCount; i++) {
        slot = &gSndManager.slots[i];
        if (slot->used != 0) {
            mSdGetStatus(i, &status);
            if (status.state > 0) {
                if (status.type == 4) {
                    if (status.bank == 0xE && found == 0) {
                        found = 1;
                        gSndAmbientHandle = i;
                        gSndAmbientNumber = slot->sound;
                        gSndAmbientVolume = (status.position >> 8) - 1;
                    }
                } else if (!(gSndManager.slots[i].flags & 1)) {
                    slot->used = 0;
                    slot->sound = 0;
                }
                mSdStop(i);
            }
        }
    }
    if (found == 0) {
        gSndAmbientNumber = 0;
    }
}
