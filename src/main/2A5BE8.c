#include "common.h"

void func_002A5BE8(void *arg0) {
    void *temp_a0;
    *((s32 *) (((u8 *) arg0) + 4)) = (s32) ((*((s32 *) (((u8 *) arg0) + 4))) - 1);
    temp_a0 = (*((void **) (((u8 *) arg0) + 8))) + 1;
    *((void **) (((u8 *) arg0) + 8)) = temp_a0;
    if (temp_a0 == (arg0 + ((*((s32 *) (((u8 *) arg0) + 0))) + 0x10))) {
        *((void **) (((u8 *) arg0) + 8)) = (void *) (arg0 + 0x10);
    }
}
