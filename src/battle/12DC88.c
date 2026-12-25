#include "common.h"
#include "battle.h"

typedef struct {
    s32 state;
    f32 level;
    f32 value;
    f32 unkC;
} Fade;

void func_0012DC88(Fade *fade, s32 on) {
    if (on != 0) {
        if (fade->state <= 0) {
            fade->state = 1;
            fade->level = 0.0f;
            fade->value = -192.0f;
            fade->unkC = 1.0f;
        }
    } else if (fade->state > 0) {
        fade->state = -1;
    }
}
