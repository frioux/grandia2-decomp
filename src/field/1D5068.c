#include "common.h"

static inline int inline_fn(void *arg0) {
    return (*((s8 *) (((u8 *) arg0) + 0x44))) * 4;
}
void ChrTenantAreaGetPoint(void *arg0, s32 arg1, void *arg2) {
    void *temp_a0;
    void *temp_a0_2;
    s32 temp_new;
    if (arg1 == 0) {
        temp_a0 = arg0 + 0xA0;
        *((f32 *) (((u8 *) arg2) + 0)) = (f32) (*((f32 *) (((u8 *) (*((s32 *) (temp_a0 + inline_fn(arg0))))) + 0x14)));
        *((f32 *) (((u8 *) arg2) + 4)) = (f32) (*((f32 *) (((u8 *) (*((s32 *) (temp_a0 + inline_fn(arg0))))) + 0x18)));
        *((f32 *) (((u8 *) arg2) + 8)) = (f32) (*((f32 *) (((u8 *) (*((s32 *) (temp_a0 + inline_fn(arg0))))) + 0x1C)));
        return;
    }
    temp_new = (arg1 * 0xC) + 0x14;
    temp_a0_2 = (*((s32 *) (((u8 *) (arg0 + inline_fn(arg0))) + 0xA0))) + temp_new;
    *((f32 *) (((u8 *) arg2) + 0)) = (f32) (*((f32 *) (((u8 *) temp_a0_2) + 0)));
    *((f32 *) (((u8 *) arg2) + 4)) = (f32) (*((f32 *) (((u8 *) temp_a0_2) + 4)));
    *((f32 *) (((u8 *) arg2) + 8)) = (f32) (*((f32 *) (((u8 *) temp_a0_2) + 8)));
}
