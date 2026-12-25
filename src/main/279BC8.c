#include "common.h"

typedef struct {
    s32 unk0;
    s32 *slot[2];
    volatile s32 unkC;
    volatile s32 unk10;
    s32 count;
} Q;

s32 func_00279BC8(Q *q, s32 base, s32 mem, s32 n) {
    s32 i;

    q->unk10 = 0;
    q->unk0 = base;
    q->count = n;
    q->unkC = 0;
    for (i = 0; i < n; i++) {
        q->slot[i] = (s32 *)(i * 0x1040 + mem);
        *q->slot[i] = 0;
    }
    return 0;
}
