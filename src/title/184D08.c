#include "common.h"
#include "field_msg.h"
#include "slots.h"

extern SndManager titleSndManager;

extern s32 gSavedStream; /* sound number of the background sound; 0: none */
extern s32 gSavedStreamSlot; /* its handle */
extern s32 gSavedStreamPosition; /* its volume */


/* Stops the sounds of the map and remembers the background sound. */
void SoundSaveAmbientAndStop(void) {
    SdStatus status;
    s32 found = 0;
    s32 i;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        SndSlot *slot = &titleSndManager.slots[i];

        if (slot->used != 0) {
            sdGetStatus(i, &status);
            if (status.state > 0) {
                if ((s8)status.type == 4) {
                    if ((s8)status.attr == 0xE && found == 0) {
                        gSavedStreamSlot = i;
                        found = 1;
                        gSavedStream = slot->sound;
                        gSavedStreamPosition = (status.volume >> 8) - 1;
                    }
                } else {
                    if (!(titleSndManager.slots[i].flags & 1)) {
                        slot->used = 0;
                        slot->sound = 0;
                    }
                    sdStop(i);
                }
            }
        }
    }
    if (found == 0) {
        gSavedStream = 0;
    }
}
