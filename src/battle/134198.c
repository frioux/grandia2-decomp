#include "common.h"
#include "battle.h"
#include "btl_actor.h"

typedef struct {
    s32 state;
    f32 level;
    f32 value;
    f32 unkC;
} Fade;
extern f32 fabsf(f32);

void IpPanelStatusIconMove(Fade *fade, f32 target) {
    if (fade->state > 0) {
        f32 d;

        if (fade->level < 1.0f) {
            fade->level += (1.0f / 32);
            if (fade->level > 1.0f) {
                fade->level = 1.0f;
            }
        }
        d = fade->value - target;
        if (fabsf(d) < 0.5f) {
            fade->value = target;
            return;
        }
        d *= 0.125f;
        if (fabsf(d) < 0.5f) {
            d = d > 0.0f ? 0.5f : -0.5f;
        }
        fade->value -= d;
    } else if (fade->state < 0) {
        if (fade->level > 0.0f) {
            fade->level -= (1.0f / 32);
            if (fade->level <= 0.0f) {
                fade->level = 0.0f;
                fade->state = 0;
            }
        }
        fade->unkC += (1.0f / 32);
    }
}
