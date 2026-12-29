#include "common.h"

extern u32 D_00238EE4;
extern u32 D_00238EE0;

s32 MapPolyGridAlloc(void) {
    u32 p = D_00238EE4;
    u32 n = p + 0x60;
    if (n >= D_00238EE0) {
        return 0;
    }
    D_00238EE4 = n;
    return p;
}
