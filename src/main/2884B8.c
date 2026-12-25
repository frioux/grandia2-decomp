#include "common.h"

void func_002884B8(void *arg0, s64 arg1) {
    void *temp_v0;
    temp_v0 = *((void **) (((u8 *) arg0) + 0x40));
    *((s32 *) (((u8 *) temp_v0) + 0x70)) = 1;
    *((s64 *) (((u8 *) temp_v0) + 0x78)) = arg1;
}
