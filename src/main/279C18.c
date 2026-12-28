#include "common.h"

void voBufDelete(void) {
}

typedef struct {
    volatile s32 unk0[3];
    volatile s32 unkC;
    volatile s32 unk10;
} Q;

s32 voBufReset(Q *q) {
    q->unk10 = 0;
    q->unkC = 0;
    return 0;
}
