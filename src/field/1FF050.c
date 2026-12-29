#include "common.h"
#include "slots.h"

extern s32 gFieldMapData;
extern s32 FieldHeapAlloc();
extern s32 D_00239504;
extern s32 gFieldCacheMap;
extern s32 gFieldCacheState;
extern s32 gFieldCache;
extern s32 D_00239590;
extern s32 D_0023959C;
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
    if (D_00239590 > 0) {
        (*((s32 (**)(s32, s32, u32)) njMemCopySQSlot))(gFieldCache, D_00239504, ((u32) (((((s32) (D_00239590 - 1)) >> 0xB) + 1) << 0xB)) >> 5);
        D_0023959C = D_00239590;
        gFieldCacheState |= 1;
        gFieldCacheMap = gFieldMap;
    }
}
