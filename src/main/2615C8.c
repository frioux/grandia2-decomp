#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec;
typedef struct {
    u32 time;
    Vec *v;
} Key;
extern f32 D_002E71A0;
extern s32 D_002E71A8;
extern s32 __th_getkeypt_main(s32, s32, f32, Key **, Key **);

s32 func_002615C8(s32 type, Vec *out, s32 i) {
    f32 t = D_002E71A0;
    Key *a, *b;

    if (type == 0x10 || type == 0x20) {
        if (__th_getkeypt_main(D_002E71A8, type, t, &a, &b) != 0) {
            Vec *va = a->v;
            Vec *vb = b->v;
            f32 k = (t - (f32)a->time) / ((f32)b->time - (f32)a->time);
            f32 j = 1.0f - k;

            out->x = j * va[i].x + k * vb[i].x;
            out->y = j * va[i].y + k * vb[i].y;
            out->z = j * va[i].z + k * vb[i].z;
            return 1;
        }
    }
    return 0;
}
