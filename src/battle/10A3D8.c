#include "common.h"

typedef struct {
    s32 code;                   /* 0 when free */
    s32 index;
    u8 pad8[0xD8];
} Slot0010A3D8;

extern Slot0010A3D8 btlParty[4];
extern u8 btlSetupParty[4];
extern s32 btlRageDisabled;

/* Gives each character of the party a slot of its own. */
void BtlPartyRecordsInit(void) {
    Slot0010A3D8 *slot;
    u8 *code;
    s32 i;
    s32 j;

    slot = btlParty;
    code = btlSetupParty;
    for (i = 0; i < 4; i++, slot++) {
        slot->index = i;
        slot->code = 0;
    }
    btlRageDisabled = 0;
    for (i = 0; i < 4; i++, code++) {
        if (*code != 0) {
            slot = btlParty;
            for (j = 0; j < 4; j++) {
                if (slot->code == 0) {
                    slot->code = *code;
                    if (*code == 2) {
                        btlRageDisabled = 1;
                    }
                    break;
                }
                if (slot->code == *code) {
                    break;
                }
                slot++;
            }
        }
    }
}
