/* Parked: score 15. The high half of the address of D_0016F328 is in a2 on the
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

extern Trail *D_0016F278[16];
typedef struct {
    s32 x;
    s32 y;
} Pair;
extern Pair D_0016F328;
extern void *func_0010F410(s32 size);

/* Makes a trail of `size` samples in a free place of the table. */
s32 func_0012F2C8(s32 size) {
    s32 i;
    Trail *trail;
    s32 n;

    for (i = 0; i < 16 && D_0016F278[i] != 0; i++) {
    }
    if (i >= 16) {
        return -1;
    }
    trail = func_0010F410(0x20);
    trail->size = size;
    D_0016F278[i] = trail;
    n = 0x18;
    trail->unk10 = 0;
    trail->unk14 = 0;
    trail->unk0 = 0;
    trail->unk18 = 0;
    trail->unk8 = D_0016F328.x;
    trail->unkC = D_0016F328.y;
    trail->samples = func_0010F410(size * n);
    return i;
}
