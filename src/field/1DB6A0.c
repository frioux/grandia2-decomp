#include "common.h"
#include "field_tenant.h"
#include "field_heap.h"

void ChrTenantAreaAlloc(s32 count) {
    D_00238DE8->count = count;
    if (count != 0) {
        ChrTenantArea *areas = func_00207490(count * sizeof(ChrTenantArea));

        if (areas != NULL) {
            D_00238DE8->areas = areas;
            return;
        }
        D_00238DE8->count = 0;
        D_00238DE8->areas = NULL;
    }
}
