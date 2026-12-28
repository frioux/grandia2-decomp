#include "common.h"
#include "field_msg.h"

extern SndManager D_00237238;
s32 func_0019C318(void) {
    s32 i;

    for (i = 0; i < D_00237238.slotCount; i++) {
        if (D_00237238.slots[i].used == 0) {
            D_00237238.slots[i].used = 1;
            return i;
        }
    }
    return -1;
}
