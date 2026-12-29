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

extern struct { u8 *base; u8 *next; } vuMtxPool;
extern u8 D_0023A1A8[];
extern s32 *D_00246D90;
extern s32 MdlPoolSelect(void *p);
extern s32 func_00209718(void);

void func_001D3CF8(void) {
    MdlPoolSelect(D_0023A1A8);
    func_00209718();
    vuMtxPool.next = vuMtxPool.base;
    *D_00246D90 = 0;
}
