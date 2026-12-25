#include "common.h"

extern u8 D_00239840[];
extern s16 D_00239842;

u8 *func_001CBB48(void) {
    return D_00239840;
}

s16 func_001CBB58(void) {
    return D_00239842;
}

void func_001CBB68(void *arg0, s32 arg1, s32 arg2) {
    void *temp_v1;
    temp_v1 = *((void **) (((u8 *) arg0) + 0x24));
    *((s32 *) (((u8 *) temp_v1) + 0x18)) = (s32) (arg1 + arg2);
    *((f32 *) (((u8 *) temp_v1) + 0xC)) = 30.0f;
    if ((*((s16 *) (((u8 *) arg0) + 8))) != 4) {
        *((s16 *) (((u8 *) arg0) + 8)) = 4;
        *((f32 *) (((u8 *) arg0) + 0x18)) = 30.0f;
    }
}
