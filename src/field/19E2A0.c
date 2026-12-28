#include "common.h"
#include "field_msg.h"
#include "slots.h"

extern SndManager D_00237238;


/* Releases every channel but those of attribute 0xE still playing. */
void SndReleaseAll(void) {
    SdStatus status;
    s32 i;

    for (i = 0; i < D_00237238.count; i++) {
        if (D_00237238.slots[i].used != 0) {
            sdGetStatus(i, &status);
            if (status.state > 0) {
                if ((s8)status.unk2 == 0xE) {
                    continue;
                }
                sdStop(i);
            }
        } else {
            sdGetStatus(i, &status);
        }
        D_00237238.slots[i].used = 0;
        D_00237238.slots[i].flags = D_00237238.slots[i].sound = 0;
    }
}
