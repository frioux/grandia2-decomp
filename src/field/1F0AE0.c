#include "common.h"

extern void *func_0021F738(s16);
extern void func_0021F778(s16);
extern s32 func_0021F8C8(s16);

s32 func_001F0AE0(void *arg0) {
    void *temp_s1;
    void *temp_v0;
    temp_s1 = arg0 + 0x20;
    if ((*((s16 *) (((u8 *) temp_s1) + 2))) == 0) {
        func_0021F778(*((s16 *) (((u8 *) arg0) + 0x20)));
        temp_v0 = func_0021F738(*((s16 *) (((u8 *) arg0) + 0x20)));
        if (temp_v0 != 0) {
            *((f32 *) (((u8 *) temp_v0) + 0x14)) = (f32) (*((s16 *) (((u8 *) temp_s1) + 4)));
            *((f32 *) (((u8 *) temp_v0) + 0x18)) = (f32) (*((s16 *) (((u8 *) temp_s1) + 6)));
            *((f32 *) (((u8 *) temp_v0) + 8)) = (f32) (*((f32 *) (((u8 *) temp_s1) + 0xC)));
            *((f32 *) (((u8 *) temp_v0) + 0xC)) = (f32) (*((f32 *) (((u8 *) temp_s1) + 8)));
            *((f32 *) (((u8 *) temp_v0) + 0x10)) = (f32) (*((f32 *) (((u8 *) temp_s1) + 0x10)));
        }
    } else {
        return func_0021F8C8(*((s16 *) (((u8 *) arg0) + 0x20)));
    }
}
