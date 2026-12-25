#include "common.h"

typedef struct {
    f32 x, y, z;
} V;
extern V *D_008459D0;
extern void func_00266F18(s32, V *, s32, s32, s32, s32);

void func_00267A70(s32 a, s32 b, V *src, s32 d) {
    V t;

    t.x = src->x;
    t.y = src->y;
    t.z = src->z;
    D_008459D0 = &t;
    func_00266F18(a, src, b, d, 4, 0);
}
