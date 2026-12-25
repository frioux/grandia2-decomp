/* score 280, 7 rows differ: same size, different instructions. */
#include "common.h"

typedef struct {
    u8 *base;
    s32 slot[2];
    s32 index;
    s32 used;
    s32 count;
} Q;
extern s32 func_00279D18(Q *);

static inline u8 *data(Q *q) {
    if (func_00279D18(q) != 0) {
        return 0;
    }
    return q->base + (q->index - q->used + q->count) % q->count * 0x8C000;
}

static inline s32 head(Q *q) {
    if (func_00279D18(q) != 0) {
        return 0;
    }
    return q->slot[(q->index - q->used + q->count) % q->count];
}

s32 func_00279D28(Q *q, u8 **out) {
    *out = data(q);
    return head(q);
}
