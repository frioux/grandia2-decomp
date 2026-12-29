#include "common.h"

typedef struct {
    f32 x, y, z;
} V;
extern V *thPolygon3DSortPos;
extern s32 njDrawFlags;
extern void thPolygon3DAdd(s32, V *, s32, s32, s32, s32);

void thPolygon3DEntry(s32 a, V *src) {
    V t;

    t.x = src->x;
    t.y = src->y;
    t.z = src->z;
    thPolygon3DSortPos = &t;
    thPolygon3DAdd(0, src, a, (njDrawFlags >> 5) & 1, 4, 2);
}
