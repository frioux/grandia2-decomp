#include "common.h"
#include "field_tenant.h"
#include "field_heap.h"

void ChrTenantAreaAlloc(s32 count) {
    chrTenantAreas->count = count;
    if (count != 0) {
        ChrTenantArea *areas = FldMemAlloc(count * sizeof(ChrTenantArea));

        if (areas != NULL) {
            chrTenantAreas->areas = areas;
            return;
        }
        chrTenantAreas->count = 0;
        chrTenantAreas->areas = NULL;
    }
}
