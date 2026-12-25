#include "common.h"

typedef struct {
    s32 unk0[4];
    volatile s32 count;
} Q;

void func_00279DE0(Q *q) {
    if (q->count > 0) {
        q->count--;
    }
}
