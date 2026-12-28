#include "common.h"

extern struct {
    u32 base;
    u32 next;
    u32 end;
} D_00238C90;

u32 func_001D3D98(void) {
    u32 p = D_00238C90.next;
    u32 next = p + 0x1778;

    if (next >= D_00238C90.end) {
        return 0;
    }
    D_00238C90.next = next;
    return p;
}
