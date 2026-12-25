#include "common.h"

extern void *func_002343D8(s32);

void func_00233A58(s32 arg0) {
    void *temp_v0;
    temp_v0 = func_002343D8(0x1000);
    if (temp_v0 != 0) {
        *((s16 *) (((u8 *) temp_v0) + 0x40)) = arg0;
    }
}
