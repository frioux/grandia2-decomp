/* Parked: score 120. The two pointers of the clearing loop are in other registers. */
#include "common.h"

typedef struct {
    u32 flags;
    f32 unk4;
    f32 x;                  /* +0x8 */
    f32 y;
    f32 z;
    f32 unk14;
    u8 pad18[0x10];
    f32 radius;             /* +0x28 */
} Lamp00123278;

typedef struct {
    u8 pad0[0xC];
    u8 area[4];
} Thing00123278;

typedef struct {
    s32 index[3];
} Nearest00123278;

extern Lamp00123278 btlLightSlots[];
extern s32 btlLightSlotCount;
extern Nearest00123278 btlLightPicked;
extern f32 envDimCur;
extern s32 UtilPointInTurnedRect(void *, f32 *, f32);
extern void EnvLightApplyPickedGa(void);

/* Picks the three lights nearest to a thing, when any are lit. */
s32 EnvLightSelectForZoneGa(Thing00123278 *thing) {
    s32 best[3];
    f32 distance[3];
    s32 i;
    s32 j;
    s32 j_b;
    Lamp00123278 *lamp;

    if (btlLightSlotCount > 0) {
        for (j_b = 0; j_b < 3; j_b++) {
            best[j_b] = 16;
            distance[j_b] = 99999.9f;
        }
        for (i = 0, lamp = btlLightSlots; i < 16; i++, lamp++) {
            if ((lamp->flags & 0x30000) == 0x30000 && lamp->unk4 > 0.0f && lamp->unk14 > 0.0f) {
                if (UtilPointInTurnedRect(thing->area, &lamp->x, lamp->radius)) {
                    for (j = 0; j < 3; j++) {
                        if (lamp->y < distance[j]) {
                            if (j < 2) {
                                best[2] = best[1];
                                distance[2] = distance[1];
                            }
                            if (j == 0) {
                                best[1] = best[0];
                                distance[1] = distance[0];
                            }
                            best[j] = i;
                            distance[j] = lamp->y;
                            break;
                        }
                    }
                }
            }
        }
        btlLightPicked.index[0] = best[0];
        btlLightPicked.index[1] = best[1];
        btlLightPicked.index[2] = best[2];
    } else if (envDimCur >= 1.0f) {
        return 0;
    }
    if (btlLightPicked.index[0] == 16 && envDimCur >= 1.0f) {
        return 0;
    }
    EnvLightApplyPickedGa();
    return 1;
}
