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

extern struct { u8 *base; u8 *next; } vuMtxPool;
extern u8 D_0023A1A8[];
extern ListHeader *D_00246D90;
extern ListHeader *fldModelTable;
extern s32 MdlPoolSelect(void *p);
extern s32 func_00209718(void);
extern void func_0020D460(void);
extern void func_00209678(void);

void func_001D3CF8(void) {
    MdlPoolSelect(D_0023A1A8);
    func_00209718();
    vuMtxPool.next = vuMtxPool.base;
    D_00246D90->count = 0;
}

void FrameListsReset(void) {
    MdlPoolSelect(D_0023A1A8);
    func_0020D460();
    func_00209678();
    fldModelTable->count = 0;
    vuMtxPool.next = vuMtxPool.base;
    D_00246D90->count = 0;
}
