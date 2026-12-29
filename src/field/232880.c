#include "common.h"
#include "ninja.h"
#include "slots.h"

extern NJS_COLOR D_002499F0[8];
extern NJS_VECTOR D_00249930[8];
extern NJS_VECTOR D_00249990[8];

/* NJS_POINT3COL, with a count that no other store passes */
typedef union {
    s32 count;
    f32 f;
} PointCount;

typedef struct {
    NJS_VECTOR *p;
    NJS_COLOR *col;
    void *tex;
    PointCount num;
} PointList;

extern PointList D_0023BA80;

/* draws the edges of a box: two faces, then the lines between them */
void DbgDrawBox(NJS_VECTOR *center, NJS_VECTOR *size, s32 color) {
    f32 hx;
    f32 hy;
    f32 hz;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 z0;
    f32 z1;
    s32 i;
    NJS_VECTOR unused[2];

    for (i = 0; i < 8; i++) {
        D_002499F0[i].color = color;
    }
    hx = size->x * 0.5f;
    hy = size->y * 0.5f;
    hz = size->z * 0.5f;
    x0 = center->x - hx;
    x1 = center->x + hx;
    y0 = center->y - hy;
    y1 = center->y + hy;
    z0 = center->z - hz;
    z1 = center->z + hz;
    D_00249930[0].x = x0;
    D_00249930[0].y = y0;
    D_00249930[0].z = z0;
    D_00249930[1].x = x0;
    D_00249930[1].y = y1;
    D_00249930[1].z = z0;
    D_00249930[2].x = x1;
    D_00249930[2].y = y0;
    D_00249930[2].z = z0;
    D_00249930[3].x = x1;
    D_00249930[3].y = y1;
    D_00249930[3].z = z0;
    D_00249930[4].x = x0;
    D_00249930[4].y = y0;
    D_00249930[4].z = z1;
    D_00249930[5].x = x0;
    D_00249930[5].y = y1;
    D_00249930[5].z = z1;
    D_00249930[6].x = x1;
    D_00249930[6].y = y0;
    D_00249930[6].z = z1;
    D_00249930[7].x = x1;
    D_00249930[7].y = y1;
    D_00249930[7].z = z1;
    D_00249990[0] = D_00249930[0];
    D_00249990[1] = D_00249930[1];
    D_00249990[2] = D_00249930[3];
    D_00249990[3] = D_00249930[2];
    D_0023BA80.num.count = 5;
    D_00249990[4] = D_00249930[0];
    (*(void (**)(NJS_POINT3COL *, s32, s32)) njDrawLine3DSlot)((NJS_POINT3COL *) &D_0023BA80, 4, 2);
    D_00249990[0] = D_00249930[4];
    D_00249990[1] = D_00249930[5];
    D_00249990[2] = D_00249930[7];
    D_00249990[3] = D_00249930[6];
    D_0023BA80.num.count = 5;
    D_00249990[4] = D_00249930[4];
    (*(void (**)(NJS_POINT3COL *, s32, s32)) njDrawLine3DSlot)((NJS_POINT3COL *) &D_0023BA80, 4, 2);
    D_00249990[0] = D_00249930[0];
    D_00249990[1] = D_00249930[4];
    D_00249990[2] = D_00249930[1];
    D_00249990[3] = D_00249930[5];
    D_00249990[4] = D_00249930[2];
    D_00249990[5] = D_00249930[6];
    D_00249990[6] = D_00249930[3];
    D_0023BA80.num.count = 8;
    D_00249990[7] = D_00249930[7];
    (*(void (**)(NJS_POINT3COL *, s32, s32)) njDrawLine3DSlot)((NJS_POINT3COL *) &D_0023BA80, 4, 0);
}
