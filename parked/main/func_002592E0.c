#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec;

void func_002592E0(Vec *tri, Vec *normal) {
    Vec a, b;

    a.x = tri[1].x - tri[0].x;
    a.y = tri[1].y - tri[0].y;
    a.z = tri[1].z - tri[0].z;
    b.x = tri[2].x - tri[0].x;
    b.y = tri[2].y - tri[0].y;
    b.z = tri[2].z - tri[0].z;
    normal->y = a.z * b.x - a.x * b.z;
    normal->z = a.x * b.y - a.y * b.x;
    normal->x = a.y * b.z - a.z * b.y;
}

