#include "common.h"

void ObjScaleByTenantAiModel(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0x24) = (f32) (*(f32 *)((u8 *)(arg0) + 0x24) * *(f32 *)((u8 *)(arg1) + 0));
    *(f32 *)((u8 *)(arg0) + 0x28) = (f32) (*(f32 *)((u8 *)(arg0) + 0x28) * *(f32 *)((u8 *)(arg1) + 4));
    *(f32 *)((u8 *)(arg0) + 0x2C) = (f32) (*(f32 *)((u8 *)(arg0) + 0x2C) * *(f32 *)((u8 *)(arg1) + 8));
}

void ObjScaleByXYZTenantAiModel(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *(f32 *)((u8 *)(arg0) + 0x24) = (f32) (*(f32 *)((u8 *)(arg0) + 0x24) * fparg0);
    *(f32 *)((u8 *)(arg0) + 0x28) = (f32) (*(f32 *)((u8 *)(arg0) + 0x28) * fparg1);
    *(f32 *)((u8 *)(arg0) + 0x2C) = (f32) (*(f32 *)((u8 *)(arg0) + 0x2C) * fparg2);
}

void ObjSetMotionTenantAiModel(void *arg0, s16 arg1, f32 fparg0) {
    *((s16 *) (((u8 *) arg0) + 0x38)) = arg1;
    *((f32 *) (((u8 *) arg0) + 0x40)) = fparg0;
}
