/* Parked: score 570. Counts damage on a unit's bar; the order of the reset stores differs. */
#include "common.h"
#include "battle.h"

typedef struct {
    s32 hits;
    s32 total;
    s32 from_hp;
    s32 unkC;
    f32 width;
    s32 delay;
    s32 timer;
} Damage137438;

typedef struct {
    s32 id;
    u8 pad4[0x12C];
    s32 max_hp;
    s32 hp;
} Unit137438;

extern Damage137438 btlHudUnitGauges[];

/* Counts damage on a unit's bar. A negative amount only holds it on screen. */
void func_00137438(s32 amount, Unit137438 *unit) {
    Damage137438 *bar = &btlHudUnitGauges[unit->id];
    s32 hits = bar->hits;

    if (hits <= 0) {
        bar->total = 0;
        hits = 0;
        bar->unkC = 0;
        bar->hits = 0;
        bar->timer = 0;
        bar->from_hp = unit->hp;
        bar->width = (f32)(unit->max_hp - unit->hp) / (f32)unit->max_hp * 76.0f + 4.0f;
    }
    if (amount >= 0) {
        bar->hits = ++hits;
        bar->total += amount;
    } else {
        bar->timer = 0x60;
    }
    if (hits >= 3) {
        bar->delay = 0xC;
    } else {
        bar->delay = 0;
    }
}
