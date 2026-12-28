#include "common.h"

typedef struct {
    s32 count;
    s32 total;
    s32 lost;
    f32 alpha;
    f32 width;
    s32 delay;
    s32 timer;
} Unk16FF50;

typedef struct {
    u8 unk0[0x130];
    s32 maxHp;
    s32 hp;
    u8 unk138[0x11C];
} Actor;

extern Actor D_00161B18[];
extern Unk16FF50 btlHudUnitGauges[12];

void BtlHudGaugeUpdate(void) {
    s32 i;
    f32 target;

    Unk16FF50 *p = btlHudUnitGauges;

    for (i = 0; i < 12; i++, p++) {
        if (p->count < 0) {
            continue;
        }
        target = (f32)(D_00161B18[i].maxHp - D_00161B18[i].hp) / (f32)D_00161B18[i].maxHp * 76.0f + 4.0f;
        if (target < p->width) {
            p->width -= 2.0f;
            if (p->width < target) {
                p->width = target;
            }
        } else if (p->width < target) {
            p->width += 2.0f;
            if (target < p->width) {
                p->width = target;
            }
        }
        if (p->count >= 2) {
            if (p->alpha < 1.0f) {
                p->alpha += 0.1f;
            } else {
                p->alpha = 1.0f;
            }
        }
        if (p->delay > 0) {
            p->delay--;
        }
        if (p->timer > 0) {
            p->timer--;
            if (p->count == 0 && p->timer <= 0) {
                p->count = -1;
            }
        }
    }
}
