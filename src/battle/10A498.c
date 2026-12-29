#include "common.h"

typedef struct {
    s32 code;                   /* 0 when free */
    s32 index;
    u8 pad8[0x200];
} Slot0010A498;

extern Slot0010A498 btlEnemies[8];
extern u8 btlSetupEnemies[8];

/* Gives each kind of enemy in the encounter's list a slot of its own. */
void BtlEnemyRecordsInit(void) {
    Slot0010A498 *slot;
    u8 *code;
    s32 i;
    s32 j;

    code = btlSetupEnemies;
    slot = btlEnemies;
    for (i = 0; i < 8; i++, slot++) {
        slot->index = i;
        slot->code = 0;
    }
    for (i = 0; i < 8; i++, code++) {
        if (*code != 0) {
            slot = btlEnemies;
            for (j = 0; j < 8; j++) {
                if (slot->code == 0) {
                    slot->code = *code;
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
