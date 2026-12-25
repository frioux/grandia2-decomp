#include "common.h"

extern void *func_001CF4E8();

f32 func_001CC380(s32 arg0, s32 arg1, void *arg2) {
    f32 temp_f0;
    f32 temp_f12;
    void *temp_v0;
    temp_v0 = func_001CF4E8();
    temp_f0 = (*((f32 *) (((u8 *) temp_v0) + 0))) - (*((f32 *) (((u8 *) arg2) + 0)));
    temp_f12 = (temp_f0 * temp_f0) + (((*((f32 *) (((u8 *) temp_v0) + 8))) - (*((f32 *) (((u8 *) arg2) + 8)))) * ((*((f32 *) (((u8 *) temp_v0) + 8))) - (*((f32 *) (((u8 *) arg2) + 8)))));
    if (temp_f12 < 0.01f) {
        return 0.0f;
    }
    return (*((f32 (**)(f32)) 0x101994))(temp_f12);
}
