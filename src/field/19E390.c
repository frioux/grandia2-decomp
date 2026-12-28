#include "common.h"
#include "field_msg.h"

extern SndManager D_00237238;

s32 SndGetStreamSound(void) {
    s32 i;
    SndStatus status;

    for (i = 0; i < D_00237238.slotCount; i++) {
        if (D_00237238.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SndStatus *))0x10222C)(i, &status) != -3 && status.type == 4) {
                return D_00237238.slots[i].sound;
            }
        }
    }
}
