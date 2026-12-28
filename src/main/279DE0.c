#include "common.h"

typedef struct {
    s32 unk0[4];
    volatile s32 count;
} Q;

void voBufDecCount(Q *q) {
    if (q->count > 0) {
        q->count--;
    }
}
