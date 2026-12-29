#include "common.h"

extern void FieldHeapFree(s32);
extern s32 gFieldCacheMap;
extern s32 gFieldCacheState;
extern s32 gFieldCache;
extern s32 gFieldTenantKeptFile;
extern s32 gFieldObjKeptFile;

void FieldMapCacheFree(void) {
    if (gFieldCacheState != 0) {
        FieldHeapFree(gFieldCache);
        gFieldCacheMap = 0xFFFF;
        gFieldCacheState = 0;
        gFieldCache = 0;
    }
}

void FieldMapFreeKeptFiles(void) {
    if (gFieldObjKeptFile != 0) {
        FieldHeapFree(gFieldObjKeptFile);
        gFieldObjKeptFile = 0;
    }
    if (gFieldTenantKeptFile != 0) {
        FieldHeapFree(gFieldTenantKeptFile);
        gFieldTenantKeptFile = 0;
    }
}
