#include "common.h"

extern s32 FldMemAlloc(s32);
extern void *chrTenants[];

void ChrTenantAlloc(s32 arg0) {
    s32 temp_v0;
    *((s32 *) (((u8 *) chrTenants[0]) + 0)) = arg0;
    if (arg0 != 0) {
        temp_v0 = FldMemAlloc(arg0 * 0xBC);
        if (temp_v0 != 0) {
            *((s32 *) (((u8 *) chrTenants[0]) + 4)) = temp_v0;
            return;
        }
        *((s32 *) (((u8 *) chrTenants[0]) + 0)) = 0;
        *((s32 *) (((u8 *) chrTenants[0]) + 4)) = 0;
    }
}

typedef struct {
    s32 count;
} ListHeader;

extern struct { u8 *base; u8 *next; } gChrTrailPool;
extern u8 gFieldMapModelPool[];
extern ListHeader *gChrTenantModelSets;
extern ListHeader *fldModelTable;
extern s32 MdlPoolSelect(void *p);
extern s32 MdlPoolReset(void);
extern void MapModelFreeTextures(void);
extern void MdlPoolClear(void);

void ChrTenantPoolReset(void) {
    MdlPoolSelect(gFieldMapModelPool);
    MdlPoolReset();
    gChrTrailPool.next = gChrTrailPool.base;
    gChrTenantModelSets->count = 0;
}

void FrameListsReset(void) {
    MdlPoolSelect(gFieldMapModelPool);
    MapModelFreeTextures();
    MdlPoolClear();
    fldModelTable->count = 0;
    gChrTrailPool.next = gChrTrailPool.base;
    gChrTenantModelSets->count = 0;
}
