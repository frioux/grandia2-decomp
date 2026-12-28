#include "common.h"

typedef struct {
    u8 *base;
    s32 pad[2];
    volatile s32 index;
} Q;
extern s32 voBufIsFull(Q *);

u8 *voBufGetData(Q *q) {
    return voBufIsFull(q) != 0 ? 0 : q->base + q->index * 0x8C000;
}
