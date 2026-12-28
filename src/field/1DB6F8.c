#include "common.h"
#include "field_tenant.h"

ChrTenantArea *ChrTenantAreaGet(s32 index) {
    if (index < 0 || index >= D_00238DE8->count) {
        return NULL;
    }
    return &D_00238DE8->areas[index];
}
