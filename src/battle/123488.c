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
extern Dim00123488 btlLightFade;
extern s32 btlFogPending;
extern void EnvStageSetFlags(s32);
extern void EnvSkySetBrightness(f32);
extern s32 BtlAreaTargetMask(Unit00123488 *);

/* Dims the field to target over some frames; with flag 1 all but the unit, the
   ones it aims at and their partners. */
void BtlLightFadeStart(Unit00123488 *unit, s32 flags, s32 frames, f32 target) {
    Unit00123488 *p;
    Unit00123488 *other;
    s32 i;
    u32 bit;
    s32 aimed;

    btlLightFade.target = target;
    btlLightFade.flags = flags;
    if (flags & 0x10) {
        EnvStageSetFlags(0x11);
        EnvSkySetBrightness(1.0f);
        btlFogPending = 1;
    } else {
        EnvStageSetFlags(1);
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
            aimed = BtlAreaTargetMask(unit);
            for (bit = 0x800, other = &btlUnits[11]; bit != 0; bit >>= 1, other--) {
                if (aimed & bit) {
                    other->flags |= 0x10;
                    if (other->partner != 0) {
                        btlUnits[other->partner].flags |= 0x10;
                    }
                }
            }
        }
        btlLightFade.step = (btlLightFade.target - btlLightFade.now) / (f32)frames;
    } else {
        btlLightFade.step = (1.0f - btlLightFade.now) / (f32)frames;
    }
}
