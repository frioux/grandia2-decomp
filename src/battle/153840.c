#include "common.h"

void BtlCamProcUseItem(void *arg0, void *arg1) {
    f32 new_var;
    void *temp_v1;
    if ((*((s32 *) (((u8 *) arg1) + 8))) == 0) {
        temp_v1 = *((void **) (((u8 *) arg1) + 0xC));
        *((s32 *) (((u8 *) arg0) + 0x4C)) = 0x3C00;
        *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
        *((f32 *) (((u8 *) arg0) + 0x34)) = (f32) (*((f32 *) (((u8 *) temp_v1) + 0x80)));
        *((f32 *) (((u8 *) arg0) + 0x38)) = 80.0f;
        new_var = (f32) (*((f32 *) (((u8 *) temp_v1) + 0x88)));
        *((s32 *) (((u8 *) arg1) + 8)) = (s32) ((*((s32 *) (((u8 *) arg1) + 8))) + 1);
        *((f32 *) (((u8 *) arg0) + 0x58)) = 180.0f;
        *((f32 *) (((u8 *) arg0) + 0x3C)) = new_var;
    }
}
