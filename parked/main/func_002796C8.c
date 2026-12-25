/* 330: register allocation of the counters. */
#include "common.h"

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

s32 func_002796C8(Q *q, s32 pos) {
    s32 found = 0;
    s32 n = q->used;
    s32 hit = 0;
    s32 first = q->end - n;
    s32 total = q->count << 11;
    s32 i;

    for (i = 0; i < n && !found; i++) {
        Seg *s = &q->segs[(first + q->slots + i) % q->slots];

        if ((pos + total - s->start) % total < s->size) {
            found = 1;
            hit = 1;
        }
    }
    return hit;
}
