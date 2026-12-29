#include "common.h"

/* A timed effect: what it is doing and for how many frames. */
typedef struct {
    s32 state;
    s32 timer;
    void *data;
} Unk1702E0;

typedef struct {
    s32 state;
    s32 timer;
    u8 unk8[0x28];
} Unk16F950;

extern Unk16F950 btlHudDamageNums[32];
extern Unk1702E0 *btlHudStatusIcons[12];
extern Unk1702E0 *btlHudStatChanges[12];

void BtlHudReleaseHeld(void) {
    Unk16F950 *e = btlHudDamageNums;
    s32 i;

    for (i = 31; i >= 0; i--, e++) {
        if (e->state != 0 && e->timer < 0) {
            e->timer = 0;
        }
    }
    for (i = 0; i < 12; i++) {
        if (btlHudStatusIcons[i] != 0 && btlHudStatusIcons[i]->timer < 0) {
            btlHudStatusIcons[i]->timer = 0;
        }
        if (btlHudStatChanges[i] != 0 && btlHudStatChanges[i]->timer < 0) {
            btlHudStatChanges[i]->timer = 0;
        }
    }
}
