#include "common.h"

void PtclBtlDustPuffUpdate(void *arg0) {
    s32 temp_v0;
    temp_v0 = *((s32 *) (((u8 *) arg0) + 0xC));
    *((s32 *) (((u8 *) arg0) + 0x1C)) = (s32) (temp_v0 >> 1);
    *((s32 *) (((u8 *) arg0) + 0xC)) = (s32) (temp_v0 + 1);
    *((f32 *) (((u8 *) arg0) + 0)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0))) - 0.020833334f);
}

void PtclBtlDustCloudUpdate(void *arg0) {
    s32 temp_v0;
    temp_v0 = *((s32 *) (((u8 *) arg0) + 0xC));
    *((s32 *) (((u8 *) arg0) + 0x1C)) = (s32) (temp_v0 >> 1);
    *((f32 *) (((u8 *) arg0) + 0)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0))) - 0.020833334f);
    *((s32 *) (((u8 *) arg0) + 0xC)) = temp_v0 + 1;
    if ((temp_v0 + 1) < 0x20) {
        *((f32 *) (((u8 *) arg0) + 4)) = (f32) ((*((f32 *) (((u8 *) arg0) + 4))) + 2.5f);
    }
    *((f32 *) (((u8 *) arg0) + 0x14)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0x14))) + 2.0f);
}
