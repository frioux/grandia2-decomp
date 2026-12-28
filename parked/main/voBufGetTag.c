/* score 40: same size as the disc; the order two fields are loaded in differs. */
#include "common.h"

typedef struct {
    u8 *base;
    s32 slot[2];
    s32 index;
    s32 used;
    s32 count;
} Q;
extern s32 voBufIsEmpty(Q *);

static inline u8 *data(Q *q) {
    u8 *ret;

    if ((voBufIsEmpty(q) == 0)) {
        ret = q->base + (q->index - q->used + q->count) % q->count * 0x8C000;
    } else {
        ret = 0;
    }
    return ret;
}

static inline s32 head(Q *q) {
    s32 ret;

    if ((voBufIsEmpty(q) == 0)) {
        ret = q->slot[(q->index - q->used + q->count) % q->count];
    } else {
        ret = 0;
    }
    return ret;
}

s32 voBufGetTag(Q *q, u8 **out) {
    *out = data(q);
    return head(q);
}
