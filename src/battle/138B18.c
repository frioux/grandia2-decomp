#include "common.h"

extern void *func_0010F410(s32);
extern s32 D_170340;

void func_00138B18(void *arg0) {
    void *temp_v0;
    void *var_a0;
    var_a0 = *((s32 *) (((*((s32 *) (((u8 *) arg0) + 0))) * 4) + ((u8 *) (&D_170340))));
    if (var_a0 == 0) {
        temp_v0 = func_0010F410(0x10);
        *((s32 *) (((*((s32 *) (((u8 *) arg0) + 0))) * 4) + ((u8 *) (&D_170340)))) = temp_v0;
        var_a0 = temp_v0;
    }
    *((f32 *) (((u8 *) var_a0) + 8)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x80)));
    *((s32 *) (((u8 *) var_a0) + 0)) = 0;
    *((s32 *) (((u8 *) var_a0) + 4)) = 0;
    *((f32 *) (((u8 *) var_a0) + 0xC)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
}
