#include "common.h"
#pragma cc 991111-01

typedef struct {
    s32 id;
    s32 partner;                /* +0x4 index of another unit, or 0 */
    s32 flags;                  /* +0x8 0x10: stays lit while the field is dimmed */
    u8 padC[0x254 - 0xC];
} Unit00123488;

typedef struct {
    s32 flags;
    f32 now;
    f32 step;
    f32 target;
} Dim00123488;

extern Unit00123488 btlUnits[];
extern Dim00123488 D_0016D720;
extern s32 D_0016189C;
extern void func_0012B4D0(s32);
extern void func_0012BD28(f32);
extern s32 func_0010CD10(Unit00123488 *);

/* Dims the field to target over some frames; with flag 1 all but the unit, the
   ones it aims at and their partners. */
void func_00123488(Unit00123488 *unit, s32 flags, s32 frames, f32 target) {
    Unit00123488 *p;
    Unit00123488 *other;
    s32 i;
    u32 bit;
    s32 aimed;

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
        for (i = 0, p = btlUnits; i < 12; i++, p++) {
            p->flags &= ~0x10;
        }
        if (unit != NULL) {
            unit->flags |= 0x10;
            if (unit->partner != 0) {
                btlUnits[unit->partner].flags |= 0x10;
            }
            aimed = func_0010CD10(unit);
            for (bit = 0x800, other = &btlUnits[11]; bit != 0; bit >>= 1, other--) {
                if (aimed & bit) {
                    other->flags |= 0x10;
                    if (other->partner != 0) {
                        btlUnits[other->partner].flags |= 0x10;
                    }
                }
            }
        }
        D_0016D720.step = (D_0016D720.target - D_0016D720.now) / (f32)frames;
    } else {
        D_0016D720.step = (1.0f - D_0016D720.now) / (f32)frames;
    }
}
