#include "common.h"

extern s32 func_0010FE10(s32, s32);

typedef struct {
    u8 pad0[4];
    s32 bounces;
    u8 pad8[8];
    f32 velocity;
    u8 pad14[4];
    f32 height;
} Bouncer;

/* A value that falls, bounces back at a quarter of the speed and comes to
 * rest at 0.1, with sound 9 on the first landing. */
void func_00132D48(Bouncer *b) {
    f32 height = b->height;
    f32 velocity = b->velocity;

    if (height != 0.1f || velocity != 0.0f) {
        f32 fallen = velocity - 1.0f;
        f32 next = height + fallen;

        b->velocity = fallen;
        b->height = next;
        if (next <= 0.1f) {
            f32 rebound;

            if (b->bounces == 0) {
                func_0010FE10(9, 0);
                b->bounces++;
            }
            rebound = b->velocity * -0.25f;
            b->velocity = rebound;
            if (rebound <= 1.0f) {
                b->height = 0.1f;
                b->velocity = 0.0f;
            } else {
                b->height = 0.2f - b->height;
            }
        }
    }
}
