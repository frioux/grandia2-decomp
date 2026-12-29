#include "common.h"
#include "field_msg.h"
#include "slots.h"

extern SndManager titleSndManager;

extern s32 D_0018F0FC; /* sound number of the background sound; 0: none */
extern s32 D_0018F100; /* its handle */
extern s32 D_0018F104; /* its volume */


/* Stops the sounds of the map and remembers the background sound. */
void func_00184D08(void) {
    SdStatus status;
    s32 found = 0;
    s32 i;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        SndSlot *slot = &titleSndManager.slots[i];

        if (slot->used != 0) {
            sdGetStatus(i, &status);
            if (status.state > 0) {
                if ((s8)status.type == 4) {
                    if ((s8)status.unk2 == 0xE && found == 0) {
                        D_0018F100 = i;
                        found = 1;
                        D_0018F0FC = slot->sound;
                        D_0018F104 = (status.unk4 >> 8) - 1;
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
        D_0018F0FC = 0;
    }
}
