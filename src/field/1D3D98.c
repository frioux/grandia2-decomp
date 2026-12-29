#include "common.h"

extern struct {
    u32 base;
    u32 next;
    u32 end;
} gChrTrailPool;

u32 ChrTrailPoolAlloc(void) {
    u32 p = gChrTrailPool.next;
    u32 next = p + 0x1778;

    if (next >= gChrTrailPool.end) {
        return 0;
    }
    gChrTrailPool.next = next;
    return p;
}
