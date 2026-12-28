#include "common.h"

typedef struct {
    f32 x, y, z;
} V;
extern V *D_008459D0;
extern s32 njDrawFlags;
extern void func_00266F18(s32, V *, s32, s32, s32, s32);

void func_002679C8(s32 a, V *src) {
    V t;

    t.x = src->x;
    t.y = src->y;
    t.z = src->z;
    D_008459D0 = &t;
    func_00266F18(0, src, a, (njDrawFlags >> 5) & 1, 4, 2);
}
