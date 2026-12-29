#include "common.h"

/* A timed effect: what it is doing and for how many frames. */
typedef struct {
    s32 state;
    s32 timer;
    void *data;
} Unk1702E0;

typedef struct {
    s32 flags;
    u8 unk4[0x250];
} Unk161B78;

extern Unk161B78 btlUnitFlags[12];
extern Unk1702E0 *btlHudMissMarkers[12];
extern void BattleFree(void *block);

void BtlHudMissMarkersUpdate(void) {
    s32 i;
    Unk1702E0 *p;

    for (i = 0; i < 12; i++) {
        p = btlHudMissMarkers[i];
        if (p != 0) {
            switch (p->state) {
            case 0:
                if (p->timer == 2) {
                    if (btlUnitFlags[i].flags & 1) {
                        BattleFree(p);
                        btlHudMissMarkers[i] = 0;
                        continue;
                    }
                } else if (p->timer >= 0x18) {
                    p->state = 1;
                    p->timer = 0;
                }
                break;
            case 1:
                if (p->timer >= 0x14) {
                    p->state = 2;
                    p->timer = 0;
                }
                break;
            case 2:
                if (p->timer >= 0x40) {
                    BattleFree(p);
                    btlHudMissMarkers[i] = 0;
                    continue;
                }
                break;
            }
            p->timer++;
        }
    }
}
