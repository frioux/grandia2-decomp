#include "common.h"

/* the movie player's ring of decoded pictures */
typedef struct {
    u8 *base;
    s32 slot[2];
    volatile s32 write;
    volatile s32 count;
    s32 size;
} VoBuf;

s32 voBufIsEmpty(VoBuf *q) {
    return *(s32 *)&q->count == 0;
}

static inline u8 *data(VoBuf *q) {
    u8 *ret;

    if (voBufIsEmpty(q) == 0) {
        ret = q->base + (q->write - q->count + q->size) % q->size * 0x8C000;
    } else {
        ret = 0;
    }
    return ret;
}

static inline s32 head(VoBuf *q) {
    s32 ret;

    if (voBufIsEmpty(q) == 0) {
        ret = q->slot[(q->write - q->count + q->size) % q->size];
    } else {
        ret = 0;
    }
    return ret;
}

s32 voBufGetTag(VoBuf *q, u8 **out) {
    *out = data(q);
    return head(q);
}
