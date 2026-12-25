#include "common.h"

extern void *D_0023A878;

void *func_00209F30(s32 arg0) {
    s8 *temp_v1;
    if ((arg0 < 0) || ((temp_v1 = *((s32 **) (((u8 *) D_0023A878) + 0x18)), (arg0 < (*(*((s32 **) (((u8 *) D_0023A878) + 0x18))))) == 0))) {
        return 0;
    }
    return temp_v1 + ((arg0 * 0x1C) + 4);
}
