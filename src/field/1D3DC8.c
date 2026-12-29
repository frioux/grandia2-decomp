#include "common.h"

extern s32 vuMtxPool;
extern s32 *chrTenants;
extern void MdlPoolSelect(s32 *);
extern s32 VuMtxMul(s32, s32);
extern s32 D_0023A1A8;
extern s32 MdlPoolGetModel(s32);

void VuMtxPoolReset(void) {
    s32 *temp_new;
    temp_new = (s32 *) (((u8 *) (&vuMtxPool)) + 0);
    *((s32 *) (((u8 *) (&vuMtxPool)) + 4)) = (s32) (*temp_new);
}

s32 ChrTenantSetCount(s32 arg0) {
    *chrTenants = arg0;
    return 1;
}

s32 ChrTenantGetCount(void) {
    return *chrTenants;
}

s32 func_001D3E08(void) {
    return *chrTenants;
}

s32 func_001D3E18(s32 arg0, s32 arg1) {
    MdlPoolSelect(&D_0023A1A8);
    return VuMtxMul(arg0, arg1);
}

s32 func_001D3E60(s32 arg0) {
    MdlPoolSelect(&D_0023A1A8);
    return MdlPoolGetModel(arg0);
}
