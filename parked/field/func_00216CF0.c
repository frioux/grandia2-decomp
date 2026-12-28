/* score 1430 - 10 instructions more than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    u8 pad0[0x32];
    u16 flags;
} S216CF0Obj;

typedef struct {
    s32 unk0;
    u32 count;
} S216CF0;

extern S216CF0 *func_00216FB0(S216CF0Obj *, s32);

f32 func_00216CF0(S216CF0Obj *arg0, s32 arg1) {
    S216CF0 *e;

    if (arg0 == 0 || (e = func_00216FB0(arg0, arg1)) == 0) {
        return 0.0f;
    }
    if (arg0->flags & 0x800) {
        return e->count - 2;
    }
    return (e->count - 1) * 2.0f;
}
