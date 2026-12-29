#include "common.h"

typedef struct {
    s32 state;
    s32 timer;
    s32 mask;
} Unk1702E0;

extern Unk1702E0 *btlHudStatChanges[12];
extern s32 btlActingUnit;
extern void BattleFree(void *block);

void BtlHudStatChangesUpdate(void) {
    s32 i;
    Unk1702E0 *p;

    for (i = 0; i < 12; i++) {
        p = btlHudStatChanges[i];
        if (p != 0) {
            if (p->timer < 0) {
                if (btlActingUnit != 12) {
                    continue;
                }
                p->timer = 0;
            }
            if (p->state < 4) {
                if (++p->timer >= 0x20) {
                    p->timer = 0;
                    p->state++;
                }
                if (p->state < 4 && !((p->mask >> p->state) & 1)) {
                    do {
                        p->state++;
                        p->timer = 0;
                    } while (p->state < 4 && !((p->mask >> p->state) & 1));
                }
            } else {
                BattleFree(btlHudStatChanges[i]);
                btlHudStatChanges[i] = 0;
            }
        }
    }
}
