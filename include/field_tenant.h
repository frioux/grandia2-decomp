/* The areas of the map that characters are tenants of. */
#ifndef FIELD_TENANT_H
#define FIELD_TENANT_H

#include "common.h"

typedef struct ChrTenantArea {
    u8 unk0[0x68];
} ChrTenantArea;

typedef struct ChrTenantAreaTable {
    s32 count;
    ChrTenantArea *areas;
} ChrTenantAreaTable;

extern ChrTenantAreaTable *chrTenantAreas;

void ChrTenantAreaAlloc(s32 count);
ChrTenantArea *ChrTenantAreaGet(s32 index);
s32 ChrTenantAreaSetUsed(u32 count);

#endif
