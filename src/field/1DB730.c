#include "common.h"

extern u32 *chrTenantAreas;

s32 ChrTenantAreaSetUsed(u32 arg0) {
    if (arg0 >= 0x9EU) {
        *chrTenantAreas = 0x9D;
        return 0;
    }
    *chrTenantAreas = arg0;
    return 1;
}
