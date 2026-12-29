#include "common.h"

extern void FieldHeapFree(s32);
extern s32 gFieldCacheMap;
extern s32 gFieldCacheState;
extern s32 gFieldCache;
extern s32 D_00239500;
extern s32 D_00239508;

void FieldMapCacheFree(void) {
    if (gFieldCacheState != 0) {
        FieldHeapFree(gFieldCache);
        gFieldCacheMap = 0xFFFF;
        gFieldCacheState = 0;
        gFieldCache = 0;
    }
}

void FieldMapFreeKeptFiles(void) {
    if (D_00239508 != 0) {
        FieldHeapFree(D_00239508);
        D_00239508 = 0;
    }
    if (D_00239500 != 0) {
        FieldHeapFree(D_00239500);
        D_00239500 = 0;
    }
}
