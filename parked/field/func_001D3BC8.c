/* Score 300: the disc copies the parameter for the list head (in a register of its own) before it
   saves the parameter's register. */
#include "common.h"

typedef struct {
    s32 count;
    void *items;
} ListHeader;

extern ListHeader *chrTenants;
extern ListHeader *D_00246D90;
extern struct {
    s32 unk0, unk4, unk8, unkC, unk10, unk14;
} D_0023A1A8;
extern struct {
    u8 *base;
    u8 *next;
    u8 *end;
} vuMtxPool;
extern void MdlPoolSelect(void *p);
extern u8 *func_002094E0(u8 *start, u8 *end, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

u8 *FrameListsInit(u8 *mem) {
    ListHeader *tenants;
    u8 *area;

    tenants = (ListHeader *) mem;
    chrTenants = tenants;
    mem += 0x800;
    D_00246D90 = (ListHeader *) mem;
    tenants->count = 0;
    tenants->items = 0;
    D_00246D90->count = 0;
    mem += 0x1000;
    MdlPoolSelect(&D_0023A1A8);
    D_0023A1A8.unk0 = 0x10;
    D_0023A1A8.unk4 = 0x20;
    D_0023A1A8.unk8 = 0x500;
    D_0023A1A8.unkC = 0x3E8;
    D_0023A1A8.unk10 = 0x140;
    D_0023A1A8.unk14 = 0x30;
    area = func_002094E0(mem, mem + 0x1C000, 0x20, 0x500, 0x3E8, 0x140);
    vuMtxPool.base = area;
    vuMtxPool.next = area;
    vuMtxPool.end = mem = area + 0x17B00;
    return mem;
}
