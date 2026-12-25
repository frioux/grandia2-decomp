#include "common.h"

typedef struct {
    u8 *base;
    s32 pad[2];
    volatile s32 index;
} Q;
extern s32 func_00279C38(Q *);

u8 *func_00279CD0(Q *q) {
    return func_00279C38(q) != 0 ? 0 : q->base + q->index * 0x8C000;
}
