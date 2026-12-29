#include "common.h"

void ObjSetAlphaTenantAiModel(u8 *p, s8 value) {
    *(s8 *)(p + 0x36) = value;
}

void ObjGetAlphaTenantAiModel(void *arg0, s32 *arg1) {
    *arg1 = (s32) *(u8 *)((u8 *)(arg0) + 0x36);
}

void ObjSetPositionTenantAiModel(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) *(f32 *)((u8 *)(arg1) + 0);
    *(f32 *)((u8 *)(arg0) + 0x10) = (f32) *(f32 *)((u8 *)(arg1) + 4);
    *(f32 *)((u8 *)(arg0) + 0x14) = (f32) *(f32 *)((u8 *)(arg1) + 8);
}

void ObjSetPositionXYZTenantAiModel(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *((f32 *) (((u8 *) arg0) + 0xC)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x10)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0x14)) = fparg2;
}
