#include "common.h"

void ObjScaleByMapLoad(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0x20) = (f32) (*(f32 *)((u8 *)(arg0) + 0x20) * *(f32 *)((u8 *)(arg1) + 0));
    *(f32 *)((u8 *)(arg0) + 0x24) = (f32) (*(f32 *)((u8 *)(arg0) + 0x24) * *(f32 *)((u8 *)(arg1) + 4));
    *(f32 *)((u8 *)(arg0) + 0x28) = (f32) (*(f32 *)((u8 *)(arg0) + 0x28) * *(f32 *)((u8 *)(arg1) + 8));
}

void ObjScaleByXYZMapLoad(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *(f32 *)((u8 *)(arg0) + 0x20) = (f32) (*(f32 *)((u8 *)(arg0) + 0x20) * fparg0);
    *(f32 *)((u8 *)(arg0) + 0x24) = (f32) (*(f32 *)((u8 *)(arg0) + 0x24) * fparg1);
    *(f32 *)((u8 *)(arg0) + 0x28) = (f32) (*(f32 *)((u8 *)(arg0) + 0x28) * fparg2);
}
