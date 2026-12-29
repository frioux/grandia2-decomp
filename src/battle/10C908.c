#include "common.h"
#include "slots.h"
#pragma oldas

typedef struct {
    u8 pad0[0x30];
    s16 *key;
    u8 pad34[4];
    f32 time;
} Anim0010C908;

extern s32 btlMotionEvents;

void BtlMotionSetTime(Anim0010C908 *anim, f32 time) {
    s16 *key = anim->key;

    anim->time = time;
    if (key != 0) {
        do {
            if (*key < 0) {
                key = 0;
                anim->key = 0;
            } else if (*key < anim->time) {
                key += 2;
                key += *key + 1;
                anim->key = key;
            } else {
                key = 0;
            }
        } while (key != 0);
    }
    btlMotionEvents = 0;
}

typedef struct  {
    f32 x;
    f32 y;
} Spot0010C988;
typedef struct  {
    u8 pad0[0x48];
    s32 state;
    u8 pad4C[4];
    s32 step;
    u8 pad54[0x1C];
    f32 radius;
    u8 pad74[0xC];
    f32 x;
    u8 pad84[4];
    f32 z;
    f32 toX;
    u8 pad90[4];
    f32 toZ;
    u8 pad98[0x1BC];
} Unit0010C988;
extern Spot0010C988 btlOpenSpotCandidates[25];
extern Unit0010C988 btlUnits[];

void BtlFindOpenSpots(Spot0010C988 *out, s32 just_one) {
    f32 best[5];
    s32 chosen[5];
    s32 j;
    Spot0010C988 *spot;
    Unit0010C988 *unit;
    f32 nearest;
    f32 away;
    f32 gap;
    f32 most;
    f32 share;
    s32 open;
    s32 pick;
    s32 i;
    s32 k;
    for (i = 0; i < 5; i++) {
        best[i] = -50000.0f;
        for (j = 0, spot = &btlOpenSpotCandidates[i * 5]; j < 5; j++, spot++) {
nearest = 50000.0f;
for (unit = btlUnits, k = 0; k < 12; k++, unit++) 
{
                if (unit->state >= 2) {
                    if ((unit->state == 0x80) && (unit->step == 0)) {
                        gap = njSqrt(((unit->toX - spot->x) * (unit->toX - spot->x)) + ((unit->toZ - spot->y) * (unit->toZ - spot->y))) - unit->radius;
                    } else {
                        gap = njSqrt(((unit->x - spot->x) * (unit->x - spot->x)) + ((unit->z - spot->y) * (unit->z - spot->y))) - unit->radius;
                    }
                    if (gap <= best[i]) {
                        nearest = gap;
                        k = 12;
                    } else
                        if (gap < nearest) {
                        nearest = gap;
                    }
                }
            }
            if (best[i] < nearest) {
                best[i] = nearest;
                chosen[i] = ((i * 4) + i) + j;
            }
        }
    }
    if (just_one == 1) {
        open = 0;
        for (i = 0; i < 5; i++) {
            if (0.0f <= best[i]) {
                open++;
            }
        }
        if (open == 0) {
            most = best[0];
            pick = chosen[0];
            for (i = 1; i < 5; i++) {
                if (most < best[i]) {
                    pick = chosen[i];
                    most = best[i];
                }
            }
            *out = btlOpenSpotCandidates[pick];
        } else {
            share = 1.0f / ((f32) open);
            for (i = 0; i < 4; i++) {
                if (0.0f <= best[i]) {
                    if ((((f32) syRand()) * (1.0f / 32768.0f)) < share) {
                        break;
                    }
                }
            }
            *out = btlOpenSpotCandidates[chosen[i]];
        }
    } else {
        for (i = 0; i < 5; i++) {
            *(out++) = btlOpenSpotCandidates[chosen[i]];
        }
    }
}
