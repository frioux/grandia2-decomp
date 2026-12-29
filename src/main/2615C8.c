#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec;
typedef struct {
    u32 time;
    Vec *v;
} Key;
extern f32 njCnkMotionFrame;
extern s32 njCnkShapeMotion;
extern s32 __th_getkeypt_main(s32, s32, f32, Key **, Key **);

s32 njCnkShapeInterpolate(s32 type, Vec *out, s32 i) {
    f32 t = njCnkMotionFrame;
    Key *a, *b;

    if (type == 0x10 || type == 0x20) {
        if (__th_getkeypt_main(njCnkShapeMotion, type, t, &a, &b) != 0) {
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
