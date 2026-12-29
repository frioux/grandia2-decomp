/* Parked: score 15. The high half of the address of fxTraceColors is in a2 on the
 * disc, in v1 here (it would need to be formed while the table address is live). */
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
    s32 n;

    for (i = 0; i < 16 && fxTraceStrips[i] != 0; i++) {
    }
    if (i >= 16) {
        return -1;
    }
    trail = BattleAlloc(0x20);
    trail->size = size;
    fxTraceStrips[i] = trail;
    n = 0x18;
    trail->unk10 = 0;
    trail->unk14 = 0;
    trail->unk0 = 0;
    trail->unk18 = 0;
    trail->unk8 = fxTraceColors.x;
    trail->unkC = fxTraceColors.y;
    trail->samples = BattleAlloc(size * n);
    return i;
}
