/* Parked: score 720 (levers). */
#include "common.h"

typedef struct {
    s32 code;
    s32 index;
    u8 pad8[0x200];
} Slot0010A498;

extern Slot0010A498 btlEnemies[];
extern u8 D_001655DC[];

void BtlEnemyRecordsInit(void) {
    s32 i;
    s32 j;
    u8 *p;
    Slot0010A498 *slot;
    for (i = 0; i < 8; i++) {
        btlEnemies[i].index = i;
        btlEnemies[i].code = 0;
    }
    p = D_001655DC;
    for (i = 0; i < 8; i++, p++) {
        do {
            if ((*p) != 0) {
                slot = btlEnemies;
                for (j = 0; j < 8; j++) {
                    if (slot->code == 0) {
                        slot->code = *p;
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
