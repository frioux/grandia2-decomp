#include "common.h"

extern void *func_001CCAD0();
extern void *func_00212DB8();
extern s32 D_00249368;

void func_00212E10(void) {
    void *temp_s0;
    void *temp_v0;
    temp_s0 = func_00212DB8();
    if (!(D_00249368 & 1)) {
        temp_v0 = func_001CCAD0();
        *((f32 *) (((u8 *) temp_s0) + 0x44)) = (f32) (*((f32 *) (((u8 *) temp_v0) + 0)));
        *((f32 *) (((u8 *) temp_s0) + 0x48)) = (f32) ((*((f32 *) (((u8 *) temp_v0) + 4))) + 180.0f);
        *((f32 *) (((u8 *) temp_s0) + 0x4C)) = (f32) (*((f32 *) (((u8 *) temp_v0) + 8)));
    }
}
