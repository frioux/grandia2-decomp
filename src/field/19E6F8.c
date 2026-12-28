#include "common.h"
#include "field_msg.h"

extern SndManager D_00237238;

extern s32 D_002467DC; /* sound number of the background sound; 0: none */
extern s32 D_002467E0; /* its handle */
extern s32 D_002467E4; /* its volume */

#define sdRelease (*(void (**)(s32))0x102240)

/* Stops the sounds of the map and remembers the background sound. */
void SndSaveAmbientAndStop(void) {
    SdStatus status;
    s32 found = 0;
    s32 i;

    for (i = 0; i < D_00237238.slotCount; i++) {
        SndSlot *slot = &D_00237238.slots[i];

        if (slot->used != 0) {
            sdGetStatus(i, &status);
            if (status.state > 0) {
                if ((s8)status.type == 4) {
                    if ((s8)status.unk2 == 0xE && found == 0) {
                        D_002467E0 = i;
                        found = 1;
                        D_002467DC = slot->sound;
                        D_002467E4 = (status.unk4 >> 8) - 1;
                    }
                } else {
                    if (!(D_00237238.slots[i].flags & 1)) {
                        slot->used = 0;
                        slot->sound = 0;
                    }
                    sdRelease(i);
                }
            }
        }
    }
    if (found == 0) {
        D_002467DC = 0;
    }
}
