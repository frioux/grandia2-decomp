#include "common.h"

void ObjGetPositionTenantAi(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg1) + 0) = (f32) *(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg1) + 4) = (f32) *(f32 *)((u8 *)(arg0) + 0xC);
    *(f32 *)((u8 *)(arg1) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0x10);
}

void ObjGetPositionXYZTenantAi(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 8);
    *arg2 = *(f32 *)((u8 *)(arg0) + 0xC);
    *arg3 = *(f32 *)((u8 *)(arg0) + 0x10);
}
