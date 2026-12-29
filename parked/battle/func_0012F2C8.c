/* Parked: score 205. The colours of the table address and two stores are in
 * other registers and order. */
#include "common.h"
#pragma nosched

typedef struct {
    s32 unk0;
    s32 size;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    void *samples;
} Trail;

extern Trail *fxTraceStrips[16];
typedef struct {
    s32 x;
    s32 y;
} Pair;
extern Pair fxTraceColors;
extern void *BattleAlloc(s32 size);

/* Makes a trail of `size` samples in a free place of the table. */
s32 FxTraceStripAlloc(s32 size) {
    s32 i;
    Trail *trail;

    for (i = 0; i < 16 && fxTraceStrips[i] != 0; i++) {
    }
    if (i >= 16) {
        return -1;
    }
    trail = BattleAlloc(0x20);
    trail->size = size;
    fxTraceStrips[i] = trail;
    trail->unk10 = 0;
    trail->unk14 = 0;
    trail->unk0 = 0;
    trail->unk18 = 0;
    trail->unk8 = fxTraceColors.x;
    trail->unkC = fxTraceColors.y;
    trail->samples = BattleAlloc(size * 0x18);
    return i;
}
