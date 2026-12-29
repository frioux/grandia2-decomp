#include "common.h"
#include "field_tenant.h"

s32 ChrTenantAreaSetUsed(u32 count) {
    if (count >= 0x9E) {
        chrTenantAreas->count = 0x9D;
        return 0;
    }
    chrTenantAreas->count = count;
    return 1;
}
