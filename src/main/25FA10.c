#include "common.h"

typedef struct {
    u64 data;
    u64 reg;
} A;

void func_0025FA10(A **p) {
    A *q = *p;

    q->data = ((u64)0x10000000 << 32) | 0x8000;
    q->reg = 0xE;
    q++;
    *p = q;
}
