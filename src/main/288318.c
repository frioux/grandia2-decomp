#include "common.h"

void func_00288318(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_v0;
    temp_v0 = *((void **) (((u8 *) arg0) + 0x40));
    *((s32 *) (((u8 *) temp_v0) + 0x94)) = arg1;
    *((s32 *) (((u8 *) temp_v0) + 0x98)) = arg2;
    *((s32 *) (((u8 *) temp_v0) + 0x9C)) = arg3;
}
