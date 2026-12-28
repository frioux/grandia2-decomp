#include "common.h"

typedef struct {
    s32 unk0[5];
    s32 unk14;
    s32 pad18[10];
    s32 sema;
} S;
extern s32 WaitSema(s32);
extern s32 SignalSema(s32);

void func_00279678(S *s) {
    WaitSema(s->sema);
    s->unk14 = (s->unk14 + 0x7FF) / 0x800 * 0x800;
    SignalSema(s->sema);
}

typedef struct {
    u8 pad0[0x10];
    s32 start;
    s32 size;
} Seg;

typedef struct {
    s32 unk0[2];
    s32 count;
    s32 unkC[17];
    Seg *segs;
    s32 slots;
    s32 used;
    s32 end;
} Q;

/* Whether a stream position falls inside one of the queued time stamp spans. */
s32 isPtsInRegion(Q *q, s32 pos) {
    s32 found;
    s32 hit;
    s32 total;
    s32 n;
    s32 i;
    s32 end;
    Seg *s;

    found = 0;
    hit = 0;
    total = q->count << 11;
    n = q->used;
    end = q->end;
    if (n > 0) {
        for (i = 0; i < n && !found; i++) {
            s = &q->segs[(end - n + q->slots + i) % q->slots];

            if ((pos + total - s->start) % total < s->size) {
                found = 1;
                hit = 1;
            }
        }
    }
    return hit;
}
