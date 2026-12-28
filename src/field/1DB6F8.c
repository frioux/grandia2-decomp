#include "common.h"

extern void *chrTenantAreas;

s32 ChrTenantAreaGet(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(chrTenantAreas) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(chrTenantAreas) + 4) + (arg0 * 0x68);
}
