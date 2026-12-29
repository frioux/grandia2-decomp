#include "common.h"

void ObjSetAngleTenantAiModel(void *arg0, void *arg1) {
    *(s32 *)((u8 *)(arg0) + 0x18) = (s32) *(s32 *)((u8 *)(arg1) + 0);
    *(s32 *)((u8 *)(arg0) + 0x1C) = (s32) *(s32 *)((u8 *)(arg1) + 4);
    *(s32 *)((u8 *)(arg0) + 0x20) = (s32) *(s32 *)((u8 *)(arg1) + 8);
}

void ObjSetScaleTenantAiModel(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0x24) = (f32) *(f32 *)((u8 *)(arg1) + 0);
    *(f32 *)((u8 *)(arg0) + 0x28) = (f32) *(f32 *)((u8 *)(arg1) + 4);
    *(f32 *)((u8 *)(arg0) + 0x2C) = (f32) *(f32 *)((u8 *)(arg1) + 8);
}

void ObjSetScaleXYZTenantAiModel(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *((f32 *) (((u8 *) arg0) + 0x24)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x28)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0x2C)) = fparg2;
}
