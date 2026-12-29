#include "common.h"

typedef struct {
    f32 x, y, z;
} V;
extern V *thPolygon3DSortPos;
extern void thPolygon3DAdd(s32, V *, s32, s32, s32, s32);

void thPolygon3DTextureHEntry(s32 a, s32 b, V *src, s32 d) {
    V t;

    t.x = src->x;
    t.y = src->y;
    t.z = src->z;
    thPolygon3DSortPos = &t;
    thPolygon3DAdd(a, src, b, d, 4, 1);
}
