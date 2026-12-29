#include "common.h"

typedef struct {
    u64 lo, hi;
} Q;

Q *dbgPacketBegin(Q *p) {
    p[0].lo = 0x1000000000000002;
    p[0].hi = 0xE;
    p[1].lo = 0;
    p[1].hi = 0x3F;
    p[2].lo = 0x40100006A9300000;
    p[2].hi = 6;
    return p + 3;
}
