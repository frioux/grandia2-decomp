#include "common.h"

void ObjGetPositionTenantAiModel(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg1) + 0) = (f32) *(f32 *)((u8 *)(arg0) + 0xC);
    *(f32 *)((u8 *)(arg1) + 4) = (f32) *(f32 *)((u8 *)(arg0) + 0x10);
    *(f32 *)((u8 *)(arg1) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0x14);
}

void ObjGetPositionXYZTenantAiModel(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 0xC);
    *arg2 = *(f32 *)((u8 *)(arg0) + 0x10);
    *arg3 = *(f32 *)((u8 *)(arg0) + 0x14);
}
