#include "common.h"

typedef struct {
    u64 lo, hi;
} Q;

Q *func_00291560(Q *p) {
    p->lo = 0x1000000000008000;
    p->hi = 0xE;
    return p + 1;
}
