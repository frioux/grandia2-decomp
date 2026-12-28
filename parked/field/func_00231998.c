/* score 1015 - 1 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} S231998;

void func_00231998(f32 x, f32 y, f32 z) {
    S231998 v[4];

    v[0].color = -1;
    v[1].color = -1;
    v[2].color = -1;
    v[3].color = -1;
    v[0].x = x;
    v[0].y = y + 25.0f;
    v[0].z = z + 25.0f;
    v[1].x = x;
    v[1].y = y - 25.0f;
    v[1].z = z + 25.0f;
    v[2].x = x;
    v[2].y = y + 25.0f;
    v[2].z = z - 25.0f;
    v[3].x = x;
    v[3].y = y - 25.0f;
    v[3].z = z - 25.0f;
    (*(void (**)(S231998 *, s32, s32))0x1005F0)(v, 4, 0);
}
