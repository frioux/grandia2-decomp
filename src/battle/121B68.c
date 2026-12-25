#include "common.h"

extern s32 D_00164BBC;

void func_00121B68(s32 arg0, f32 fparg0, f32 fparg1) {
    void *temp_v1;
    if (arg0 >= 0) {
        temp_v1 = (s32 *) ((arg0 * 0x2C) + ((u8 *) (&D_00164BBC)));
        *((f32 *) (((u8 *) temp_v1) + 0)) = fparg0;
        *((f32 *) (((u8 *) temp_v1) + 4)) = fparg1;
    }
}
