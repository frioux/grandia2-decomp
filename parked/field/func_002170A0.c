/* score 165 - 1 instructions more than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    u8 pad0[0x34];
    u16 flags;
    u8 alpha;
} S2170A0;

void func_002170A0(S2170A0 *obj) {
    f32 color[4];
    f32 a;
    s32 mode;

    if (obj->alpha == 0xFF) {
        (*(void (**)(s32))0x100594)(**(s32 **)0x102034 & ~0x830);
    } else {
        a = obj->alpha / 255.0f;
        mode = 0x810;
        if (obj->flags & 1) {
            color[0] = a;
            color[1] = 0.0f;
            color[2] = 0.0f;
            color[3] = 0.0f;
        } else {
            mode = 0x820;
            color[0] = a - 1.0f;
            color[1] = 0.0f;
            color[2] = 0.0f;
            color[3] = 0.0f;
        }
        (*(void (**)(s32))0x100594)(**(s32 **)0x102034 | mode);
        (*(void (**)(u32, s32))0x10097C)(0xFFFFFFFF, 0x800);
        (*(void (**)(f32 *))0x100980)(color);
    }
}
