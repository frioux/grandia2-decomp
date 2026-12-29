/* Parked: score 630. Ribbon trails of an effect; two saved registers swap between the counters. */
#include "common.h"

typedef struct  {
    s32 words[3];
} Vec0012F938;
typedef struct  {
    s32 x;
    s32 y;
    s32 z;
    s32 key;
} Point0012F938;
typedef struct  {
    u8 pad0[0x24];
    s32 trails[2];
    s32 state[4];
    Point0012F938 points[4];
} Effect0012F938;
typedef struct  {
    Vec0012F938 a;
    Vec0012F938 b;
} Edge0012F938;
typedef struct  {
    s32 pos;
    s32 length;
    u8 pad8[8];
    s32 count;
    s32 full;
    u8 pad18[4];
    Edge0012F938 *edges;
} Trail0012F938;
extern Trail0012F938 *fxTraceStrips[];
extern void BtlUnitCalcModelPoints();
extern Vec0012F938 *UnitPartPosition(s32 unit, s32 part);

void FxTraceRecordPoints(Effect0012F938 *effect, s32 *unit, s32 mode) {
    s32 order[4];
    s32 fixed[4];
    Vec0012F938 places[4];
    Point0012F938 moved[4];
    Trail0012F938 *trail;
    s32 m;
    s32 n;
    s32 i;
    s32 i_b;
    s32 j;
    s32 k;
    m = 0;
    n = 0;
    if (mode == 0) {
        for (k = 0; k < 4; k++) {
            if (effect->state[k] < 2) {
                for (j = n; (j > 0) && (effect->points[k].key < effect->points[order[j - 1]].key); j--) {
                    do {
                    }
                    while (0);
                    order[j] = order[j - 1];
                }
                order[j] = k;
                n++;
            }
        }
    } else {
        for (k = 0; k < 4; k++) {
            switch (effect->state[k]) {
                case 0:
                    for (j = n; (j > 0) && (effect->points[k].key < effect->points[order[j - 1]].key); j--) {
                    do {
                    }
                    while (0);
                    order[j] = order[j - 1];
                }
                    order[j] = k;
                    n++;
                    break;
                case 1:
                    fixed[m] = k;
                    m++;
                    break;
            }
        }
    }
    do {
        if (n > 0) {
            for (i_b = 0; i_b < n; i_b++) {
                moved[i_b] = effect->points[order[i_b]];
            }
            do {
                BtlUnitCalcModelPoints(unit, moved, n);
            }
            while (0);
            for (i = 0; i < n; i++) {
                places[order[i]] = *((Vec0012F938 *) (&moved[i]));
            }
        }
    }
    while (0);
    for (i = 0; i < m; i++) {
        places[fixed[i]] = *UnitPartPosition(*unit, effect->points[fixed[i]].key);
    }
    for (i = 0; i < 2; i++) {
        if (effect->trails[i] >= 0) {
            trail = fxTraceStrips[effect->trails[i]];
            if ((++trail->pos) >= trail->length) {
                trail->pos = 0;
            }
            if (trail->full == 0) {
                if ((++trail->count) >= trail->length) {
                    trail->full = 1;
                }
            }
            trail->edges[trail->pos].a = places[(i * 2) + 1];
            trail->edges[trail->pos].b = places[i * 2];
        }
    }
}
