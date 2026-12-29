#include "common.h"

static inline f32 inline_fn(void *arg0) {
    return (f32) (*((f32 *) (((u8 *) arg0) + 0x18)));
}

void LightGetDirectionTenant(void *arg0, void *arg1) {
    arg1 = ((u8 *) arg1) + 0;
    *((f32 *) arg1) = (f32) (*((f32 *) (((u8 *) arg0) + 0x10)));
    arg1 = arg1 + 4;
    *((f32 *) (((u8 *) arg1) + 0x0)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x14)));
    *((f32 *) (((u8 *) arg1) + 4)) = inline_fn(arg0);
}
