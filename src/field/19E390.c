#include "common.h"
#include "field_msg.h"
#include "slots.h"

extern SndManager gSndManager;

s32 SndGetStreamSound(void) {
    s32 i;
    SndStatus status;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SndStatus *))sdGetStatusSlot)(i, &status) != -3 && status.type == 4) {
                return gSndManager.slots[i].sound;
            }
        }
    }
}
