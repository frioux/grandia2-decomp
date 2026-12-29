#include "common.h"

typedef struct {
    s32 unk0[4];
    s32 x, y;
} W;
extern void dbgPrint(s32, s32, s32, s32);

void dbgWindowPrint(W *w, s32 x, s32 y, s32 a, s32 b) {
    dbgPrint(a, w->x + x, w->y + y, b);
}

typedef struct {
    u64 lo, hi;
} Q;

Q *dbgPacketEnd(Q *p) {
    p->lo = 0x1000000000008000;
    p->hi = 0xE;
    return p + 1;
}
