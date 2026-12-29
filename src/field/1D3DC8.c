#include "common.h"

extern s32 gChrTrailPool;
extern s32 *chrTenants;
extern void MdlPoolSelect(s32 *);
extern s32 MdlPoolAddModel(s32, s32);
extern s32 gFieldMapModelPool;
extern s32 MdlPoolGetModel(s32);

void ChrTrailPoolReset(void) {
    s32 *temp_new;
    temp_new = (s32 *) (((u8 *) (&gChrTrailPool)) + 0);
    *((s32 *) (((u8 *) (&gChrTrailPool)) + 4)) = (s32) (*temp_new);
}

s32 ChrTenantSetCount(s32 arg0) {
    *chrTenants = arg0;
    return 1;
}

s32 ChrTenantGetCount(void) {
    return *chrTenants;
}

s32 ChrTenantCountGet(void) {
    return *chrTenants;
}

s32 ChrTenantMdlPoolAddModel(s32 arg0, s32 arg1) {
    MdlPoolSelect(&gFieldMapModelPool);
    return MdlPoolAddModel(arg0, arg1);
}

s32 ChrTenantPoolGetModel(s32 arg0) {
    MdlPoolSelect(&gFieldMapModelPool);
    return MdlPoolGetModel(arg0);
}
