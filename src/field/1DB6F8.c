#include "common.h"
#include "field_tenant.h"

ChrTenantArea *ChrTenantAreaGet(s32 index) {
    if (index < 0 || index >= chrTenantAreas->count) {
        return NULL;
    }
    return &chrTenantAreas->areas[index];
}
