#include "common.h"
#include "battle.h"

typedef struct {
    f32 alpha;
    f32 size;
    f32 age[2];             /* +0x8 */
    s32 side[2];            /* +0x10 */
    s32 angle[2];           /* +0x18 */
} Ripple0012E4C8;

extern Ripple0012E4C8 D_0016F0F8[];

void func_0012E4A0(s32 *p) {
    Ripple0012E4C8 *r = (Ripple0012E4C8 *)(*p * sizeof(Ripple0012E4C8) + (s32)D_0016F0F8);

    r->size = 1.5f;
}

typedef struct {
    s32 id;
} Unit0012E4C8;

extern s32 D_00165C50[];

/* Ages the two ripples under a unit, starting new ones at random. */
void func_0012E4C8(Unit0012E4C8 *unit) {
    Ripple0012E4C8 *ripple = &D_0016F0F8[unit->id];
    s32 i;

    if (ripple->alpha <= 0.0f) {
        if (D_00165C50[unit->id] <= 0) {
            return;
        }
        ripple->alpha = 1.0f;
        ripple->size = 2.5f;
        ripple->age[1] = 0.0f;
        ripple->age[0] = 0.0f;
    }
    if (D_00165C50[unit->id] <= 0) {
        ripple->alpha -= 1.0f / 32.0f;
    }
    if (ripple->size > 0.0f) {
        ripple->size -= 1.0f / 32.0f;
    }
    if (ripple->size <= 1.5f) {
        for (i = 0; i < 2; i++) {
            if (ripple->age[i] <= 0.0f) {
                if ((*(s32 (**)(void))0x101970)() * (1.0f / 32768.0f) <= 1.5f - 2.0f * ripple->age[i == 0]) {
                    ripple->side[i] = i;
                    ripple->age[i] = 4.0f / 3.0f;
                    ripple->angle[i] = (s32)((*(s32 (**)(void))0x101970)() * (1.0f / 32768.0f) * 65536.0f);
                }
            } else {
                ripple->age[i] -= 1.0f / 24.0f;
            }
        }
    }
}
