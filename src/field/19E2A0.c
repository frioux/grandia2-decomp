#include "common.h"
#include "field_msg.h"
#include "slots.h"

extern SndManager gSndManager;


/* Releases every channel but those of attribute 0xE still playing. */
void SndReleaseAll(void) {
    SdStatus status;
    s32 i;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used != 0) {
            sdGetStatus(i, &status);
            if (status.state > 0) {
                if ((s8)status.attr == 0xE) {
                    continue;
                }
                sdStop(i);
            }
        } else {
            sdGetStatus(i, &status);
        }
        gSndManager.slots[i].used = 0;
        gSndManager.slots[i].flags = gSndManager.slots[i].sound = 0;
    }
}
