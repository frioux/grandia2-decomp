#include "common.h"

void func_00127730(void *arg0, void *arg1) {
    s32 temp_v0;
    void *temp_v1;
    u8 *temp_new;
    temp_v1 = *((void **) (((u8 *) arg1) + 0xC));
    temp_new = (u8 *) (temp_v1 + 0x80);
    if ((*((s32 *) (((u8 *) arg1) + 8))) == 0) {
        *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
        *((f32 *) (((u8 *) arg0) + 0x34)) = (f32) (*((f32 *) (((u8 *) temp_v1) + 0x80)));
        *((f32 *) (((u8 *) arg0) + 0x38)) = 100.0f;
        *((s32 *) (((u8 *) arg1) + 4)) = 0x40;
        *((f32 *) (((u8 *) arg0) + 0x3C)) = (f32) (*((f32 *) (temp_new + 8)));
        *((s32 *) (((u8 *) arg1) + 8)) = (s32) ((*((s32 *) (((u8 *) arg1) + 8))) + 1);
    }
    temp_v0 = *((s32 *) (((u8 *) arg1) + 4));
    if (temp_v0 > 0) {
        *((s32 *) (((u8 *) arg1) + 4)) = (s32) (temp_v0 - 1);
    }
    *((f32 *) (((u8 *) arg0) + 0x58)) = 640.0f;
}
