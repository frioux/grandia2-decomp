#include "common.h"
#include "slots.h"

extern s32 gFieldMapData;
extern s32 FieldHeapAlloc();
extern s32 gFieldObjArenaFile;
extern s32 gFieldCacheMap;
extern s32 gFieldCacheState;
extern s32 gFieldCache;
extern s32 gFieldObjArenaFileSize;
extern s32 gFieldCacheSize;
extern s32 gFieldMap;

s32 FieldMapGetData(void) {
    return gFieldMapData;
}

void FieldMapCacheSave(void) {
    if (gFieldCache == 0) {
        gFieldCacheState = 1;
        gFieldCacheMap = 0xFFFF;
        gFieldCache = FieldHeapAlloc(0x100000);
    }
    if (gFieldObjArenaFileSize > 0) {
        (*((s32 (**)(s32, s32, u32)) njMemCopySQSlot))(gFieldCache, gFieldObjArenaFile, ((u32) (((((s32) (gFieldObjArenaFileSize - 1)) >> 0xB) + 1) << 0xB)) >> 5);
        gFieldCacheSize = gFieldObjArenaFileSize;
        gFieldCacheState |= 1;
        gFieldCacheMap = gFieldMap;
    }
}
