#include "common.h"

void ObjGetAngleTenantAiModel(void *arg0, void *arg1) {
    *(s32 *)((u8 *)(arg1) + 0) = (s32) *(s32 *)((u8 *)(arg0) + 0x18);
    *(s32 *)((u8 *)(arg1) + 4) = (s32) *(s32 *)((u8 *)(arg0) + 0x1C);
    *(s32 *)((u8 *)(arg1) + 8) = (s32) *(s32 *)((u8 *)(arg0) + 0x20);
}

void ObjGetScaleTenantAiModel(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg1) + 0) = (f32) *(f32 *)((u8 *)(arg0) + 0x24);
    *(f32 *)((u8 *)(arg1) + 4) = (f32) *(f32 *)((u8 *)(arg0) + 0x28);
    *(f32 *)((u8 *)(arg1) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0x2C);
}

void ObjGetScaleXYZTenantAiModel(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 0x24);
    *arg2 = *(f32 *)((u8 *)(arg0) + 0x28);
    *arg3 = *(f32 *)((u8 *)(arg0) + 0x2C);
}

void ObjTranslateTenantAiModel(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) (*(f32 *)((u8 *)(arg0) + 0xC) + *(f32 *)((u8 *)(arg1) + 0));
    *(f32 *)((u8 *)(arg0) + 0x10) = (f32) (*(f32 *)((u8 *)(arg0) + 0x10) + *(f32 *)((u8 *)(arg1) + 4));
    *(f32 *)((u8 *)(arg0) + 0x14) = (f32) (*(f32 *)((u8 *)(arg0) + 0x14) + *(f32 *)((u8 *)(arg1) + 8));
}

void ObjTranslateXYZTenantAiModel(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) (*(f32 *)((u8 *)(arg0) + 0xC) + fparg0);
    *(f32 *)((u8 *)(arg0) + 0x10) = (f32) (*(f32 *)((u8 *)(arg0) + 0x10) + fparg1);
    *(f32 *)((u8 *)(arg0) + 0x14) = (f32) (*(f32 *)((u8 *)(arg0) + 0x14) + fparg2);
}
