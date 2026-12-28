#include "common.h"

extern u32 *D_00238DE8;

s32 ChrTenantAreaSetCount(u32 arg0) {
    if (arg0 >= 0x9EU) {
        *D_00238DE8 = 0x9D;
        return 0;
    }
    *D_00238DE8 = arg0;
    return 1;
}
