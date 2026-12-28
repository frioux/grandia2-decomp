#include "common.h"

extern void func_001F8380();
extern u32 D_0024740C;
extern u32 D_00247410;

u32 FieldScratchAlloc(u32 arg0) {
    u32 temp_a0;
    u32 temp_a1;
    s32 temp_new;
    temp_a1 = D_0024740C;
    temp_new = ((arg0 >> 2) * 4) + 0x10;
    temp_a0 = temp_a1 + temp_new;
    if (temp_a0 >= ((u32) D_00247410)) {
        func_001F8380(0, temp_a1);
        return 0U;
    }
    D_0024740C = temp_a0;
    return temp_a1;
}
