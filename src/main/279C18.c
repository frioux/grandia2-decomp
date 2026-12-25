#include "common.h"

void func_00279C18(void) {
}

typedef struct {
    volatile s32 unk0[3];
    volatile s32 unkC;
    volatile s32 unk10;
} Q;

s32 func_00279C20(Q *q) {
    q->unk10 = 0;
    q->unkC = 0;
    return 0;
}
