/* Parked: score 480. The loop over the units keeps its pointer 8 past the unit. */
#include "common.h"
#include "battle.h"

typedef struct {
    s32 id;
    u32 partner;            /* +0x4 */
    u32 flags;              /* +0x8 */
    u8 pad[0x248];
} Unit00123488;

typedef struct {
    s32 flags;
    f32 now;
    f32 step;
    f32 target;
} Dim00123488;

extern Unit00123488 D_00161B18_[] asm("D_00161B18");
extern Dim00123488 D_0016D720;
extern s32 D_0016189C;
extern void func_0012B4D0(s32);
extern void func_0012BD28(f32);
extern s32 func_0010CD10(Unit00123488 *);

/* Starts the darkening of the stage, keeping `unit`, its partner and whom it
 * aims at lit. */
void func_00123488(Unit00123488 *unit, s32 flags, s32 frames, f32 target) {
    s32 i;
    u32 bit;
    s32 aimed;
    Unit00123488 *other;

    D_0016D720.target = target;
    D_0016D720.flags = flags;
    if (flags & 0x10) {
        func_0012B4D0(0x11);
        func_0012BD28(1.0f);
        D_0016189C = 1;
    } else {
        func_0012B4D0(1);
    }
    if (frames <= 0) {
        frames = 1;
    }
    if (flags & 1) {
        for (i = 0; i < 12; i++) {
            D_00161B18_[i].flags &= ~0x10;
        }
        if (unit != NULL) {
            unit->flags |= 0x10;
            if (unit->partner != 0) {
                D_00161B18_[unit->partner].flags |= 0x10;
            }
            aimed = func_0010CD10(unit);
            for (bit = 0x800, other = &D_00161B18_[11]; bit != 0; bit >>= 1, other--) {
                if (aimed & bit) {
                    other->flags |= 0x10;
                    if (other->partner != 0) {
                        D_00161B18_[other->partner].flags |= 0x10;
                    }
                }
            }
        }
        D_0016D720.step = (D_0016D720.target - D_0016D720.now) / (f32)frames;
    } else {
        D_0016D720.step = (1.0f - D_0016D720.now) / (f32)frames;
    }
}
