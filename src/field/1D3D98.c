#include "common.h"

extern struct {
    u32 base;
    u32 next;
    u32 end;
} vuMtxPool;

u32 VuMtxPoolAlloc(void) {
    u32 p = vuMtxPool.next;
    u32 next = p + 0x1778;

    if (next >= vuMtxPool.end) {
        return 0;
    }
    vuMtxPool.next = next;
    return p;
}
