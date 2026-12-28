#include "common.h"
#include "field_tenant.h"

s32 ChrTenantAreaSetCount(u32 count) {
    if (count >= 0x9E) {
        D_00238DE8->count = 0x9D;
        return 0;
    }
    D_00238DE8->count = count;
    return 1;
}
