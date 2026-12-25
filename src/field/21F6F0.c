#include "common.h"

extern s32 *D_0024950C;

s32 func_0021F6F0(void) {
    return *D_0024950C;
}

void *func_0021F700(s32 arg0) {
    s32 *temp_v1;
    s32 temp_new;
    temp_v1 = D_0024950C;
    temp_new = *temp_v1;
    if ((arg0 < 0) || (arg0 >= temp_new)) {
        return 0;
    }
    return (s32 *) (((u8 *) temp_v1) + ((arg0 * 0x3C) + 4));
}
