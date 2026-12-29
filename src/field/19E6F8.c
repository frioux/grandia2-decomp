#include "common.h"
#include "field_msg.h"
#include "slots.h"

extern SndManager gSndManager;

extern s32 gSndAmbientNumber; /* sound number of the background sound; 0: none */
extern s32 gSndAmbientHandle; /* its handle */
extern s32 gSndAmbientVolume; /* its volume */


/* Stops the sounds of the map and remembers the background sound. */
void SndSaveAmbientAndStop(void) {
    SdStatus status;
    s32 found = 0;
    s32 i;

    for (i = 0; i < gSndManager.slotCount; i++) {
        SndSlot *slot = &gSndManager.slots[i];

        if (slot->used != 0) {
            sdGetStatus(i, &status);
            if (status.state > 0) {
                if ((s8)status.type == 4) {
                    if ((s8)status.attr == 0xE && found == 0) {
                        gSndAmbientHandle = i;
                        found = 1;
                        gSndAmbientNumber = slot->sound;
                        gSndAmbientVolume = (status.volume >> 8) - 1;
                    }
                } else {
                    if (!(gSndManager.slots[i].flags & 1)) {
                        slot->used = 0;
                        slot->sound = 0;
                    }
                    sdStop(i);
                }
            }
        }
    }
    if (found == 0) {
        gSndAmbientNumber = 0;
    }
}
