#include "common.h"

typedef struct {
    s32 count;
    void *items;
} ListHeader;

extern ListHeader *chrTenants;
extern ListHeader *gChrTenantModelSets;
extern struct {
    s32 unk0, unk4, unk8, unkC, unk10, unk14;
} gFieldMapModelPool;
extern struct {
    u8 *base;
    u8 *next;
    u8 *end;
} gChrTrailPool;
extern void MdlPoolSelect(void *p);
extern u8 *MdlPoolLayout(u8 *start, u8 *end, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

u8 *FrameListsInit(u8 *mem) {
    u8 *area;

    chrTenants = (ListHeader *) mem;
    mem += 0x800;
    gChrTenantModelSets = (ListHeader *) mem;
    chrTenants->count = 0;
    chrTenants->items = 0;
    gChrTenantModelSets->count = 0;
    mem += 0x1000;
    MdlPoolSelect(&gFieldMapModelPool);
    gFieldMapModelPool.unk0 = 0x10;
    gFieldMapModelPool.unk4 = 0x20;
    gFieldMapModelPool.unk8 = 0x500;
    gFieldMapModelPool.unkC = 0x3E8;
    gFieldMapModelPool.unk10 = 0x140;
    gFieldMapModelPool.unk14 = 0x30;
    area = MdlPoolLayout(mem, mem + 0x1C000, 0x20, 0x500, 0x3E8, 0x140);
    gChrTrailPool.base = area;
    gChrTrailPool.next = area;
    gChrTrailPool.end = mem = area + 0x17B00;
    return mem;
}
