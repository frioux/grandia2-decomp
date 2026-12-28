#include "common.h"

extern s32 vuMtxPool;
extern s32 *D_00246D88;
extern void func_002093F8(s32 *);
extern s32 VuMtxMul(s32, s32);
extern s32 D_0023A1A8;
extern s32 func_00209F30(s32);

void VuMtxPoolReset(void) {
    s32 *temp_new;
    temp_new = (s32 *) (((u8 *) (&vuMtxPool)) + 0);
    *((s32 *) (((u8 *) (&vuMtxPool)) + 4)) = (s32) (*temp_new);
}

s32 func_001D3DE0(s32 arg0) {
    *D_00246D88 = arg0;
    return 1;
}

s32 func_001D3DF8(void) {
    return *D_00246D88;
}

s32 func_001D3E08(void) {
    return *D_00246D88;
}

s32 func_001D3E18(s32 arg0, s32 arg1) {
    func_002093F8(&D_0023A1A8);
    return VuMtxMul(arg0, arg1);
}

s32 func_001D3E60(s32 arg0) {
    func_002093F8(&D_0023A1A8);
    return func_00209F30(arg0);
}
