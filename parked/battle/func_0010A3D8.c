/* Parked: score 1195. */
#include "common.h"
/* G: 8 */

typedef struct  {
    s32 code;
    s32 index;
    u8 pad8[0xD8];
} Slot0010A3D8;
extern Slot0010A3D8 btlParty[];
extern u8 D_001655D8[];
extern s32 btlRageDisabled;

void BtlPartyRecordsInit(void) {
    s32 i;
    s32 j;
    u8 *p;
    Slot0010A3D8 *slot;
    for (i = 0; i < 4; i++) {
        btlParty[i].index = i;
        btlParty[i].code = 0;
    }
    btlRageDisabled = 0;
    p = D_001655D8;
    for (i = 0; i < 4; i++, p++) {
        do {
            if ((*p) != 0) {
                slot = btlParty;
                for (j = 0; j < 4; j++) {
                    if (slot->code == 0) {
                        slot->code = *p;
                        do {
                            if ((*p) == 2) {
                                btlRageDisabled = 1;
                            }
                        }
                        while (0);
                        break;
                    }
                    if (slot->code == (*p)) {
                        break;
                    }
                    slot++;
                }
            }
        }
        while (0);
    }
}
