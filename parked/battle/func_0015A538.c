/* Parked: score 1890. score about 2000. Random pick among matching units; loop registers differ. */
#include "common.h"
#pragma cc 991111-01
#pragma nosched
#include "battle.h"

typedef struct {
    u8 pad0[0x48];
    s32 state;
    u8 pad4C[0x174];
    u32 flags;
    u8 pad1C4[0x90];
} Unit15A538;

extern Unit15A538 D_00161B18_[] asm("D_00161B18");

/* Picks at random one of the units from `from` up to `to` whose flags under
 * `mask` equal `value`. */
void func_0015A538(s32 *choice, s32 from, s32 to, u32 mask, s32 value) {
    f32 r = (f32)(*(s32 (**)(void))0x101970)() * 3.0517578125e-05f;
    s32 count = 0;
    s32 i;

    for (i = from; i < to; i++) {
        if (D_00161B18_[i].state >= 0x40 && (D_00161B18_[i].flags & mask) == value) {
            count++;
        }
    }
    if (count != 0) {
        f32 step = 1.0f / (f32)count;

        for (i = from; i < to - 1; i++) {
            if (D_00161B18_[i].state >= 0x40 && (D_00161B18_[i].flags & mask) == value) {
                r -= step;
                if (r <= 0.0f) {
                    break;
                }
            }
        }
//{
        choice[1] = choice[3] = choice[2] = i;
//|
        choice[1] = i;
        choice[3] = i;
        choice[2] = i;
//|
        choice[2] = choice[3] = choice[1] = i;
//}
    }
}
