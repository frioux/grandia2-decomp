#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

typedef struct {
    f32 alpha;
    f32 size;
    f32 age[2];             /* +0x8 */
    s32 side[2];            /* +0x10 */
    s32 angle[2];           /* +0x18 */
} Ripple0012E4C8;

extern Ripple0012E4C8 fxStoredDamageMarks[];

void FxStoredDamageMarkBurst(s32 *p) {
    Ripple0012E4C8 *r = (Ripple0012E4C8 *)(*p * sizeof(Ripple0012E4C8) + (s32)fxStoredDamageMarks);

    r->size = 1.5f;
}

typedef struct {
    s32 id;
} Unit0012E4C8;

extern s32 btlHitStoredDamage[];

/* Ages the two ripples under a unit, starting new ones at random. */
void FxStoredDamageMarkUpdate(Unit0012E4C8 *unit) {
    Ripple0012E4C8 *ripple = &fxStoredDamageMarks[unit->id];
    s32 i;

    if (ripple->alpha <= 0.0f) {
        if (btlHitStoredDamage[unit->id] <= 0) {
            return;
        }
        ripple->alpha = 1.0f;
        ripple->size = 2.5f;
        ripple->age[1] = 0.0f;
        ripple->age[0] = 0.0f;
    }
    if (btlHitStoredDamage[unit->id] <= 0) {
        ripple->alpha -= 1.0f / 32.0f;
    }
    if (ripple->size > 0.0f) {
        ripple->size -= 1.0f / 32.0f;
    }
    if (ripple->size <= 1.5f) {
        for (i = 0; i < 2; i++) {
            if (ripple->age[i] <= 0.0f) {
                if (syRand() * (1.0f / 32768.0f) <= 1.5f - 2.0f * ripple->age[i == 0]) {
                    ripple->side[i] = i;
                    ripple->age[i] = 4.0f / 3.0f;
                    ripple->angle[i] = (s32)(syRand() * (1.0f / 32768.0f) * 65536.0f);
                }
            } else {
                ripple->age[i] -= 1.0f / 24.0f;
            }
        }
    }
}
