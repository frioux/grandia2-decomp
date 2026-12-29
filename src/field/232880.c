#include "common.h"
#include "ninja.h"
#include "slots.h"

extern NJS_COLOR gDbgBoxColors[8];
extern NJS_VECTOR gDbgBoxCorners[8];
extern NJS_VECTOR gDbgBoxPoints[8];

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

extern PointList gDbgBoxLines;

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
        gDbgBoxColors[i].color = color;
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
    gDbgBoxCorners[0].x = x0;
    gDbgBoxCorners[0].y = y0;
    gDbgBoxCorners[0].z = z0;
    gDbgBoxCorners[1].x = x0;
    gDbgBoxCorners[1].y = y1;
    gDbgBoxCorners[1].z = z0;
    gDbgBoxCorners[2].x = x1;
    gDbgBoxCorners[2].y = y0;
    gDbgBoxCorners[2].z = z0;
    gDbgBoxCorners[3].x = x1;
    gDbgBoxCorners[3].y = y1;
    gDbgBoxCorners[3].z = z0;
    gDbgBoxCorners[4].x = x0;
    gDbgBoxCorners[4].y = y0;
    gDbgBoxCorners[4].z = z1;
    gDbgBoxCorners[5].x = x0;
    gDbgBoxCorners[5].y = y1;
    gDbgBoxCorners[5].z = z1;
    gDbgBoxCorners[6].x = x1;
    gDbgBoxCorners[6].y = y0;
    gDbgBoxCorners[6].z = z1;
    gDbgBoxCorners[7].x = x1;
    gDbgBoxCorners[7].y = y1;
    gDbgBoxCorners[7].z = z1;
    gDbgBoxPoints[0] = gDbgBoxCorners[0];
    gDbgBoxPoints[1] = gDbgBoxCorners[1];
    gDbgBoxPoints[2] = gDbgBoxCorners[3];
    gDbgBoxPoints[3] = gDbgBoxCorners[2];
    gDbgBoxLines.num.count = 5;
    gDbgBoxPoints[4] = gDbgBoxCorners[0];
    (*(void (**)(NJS_POINT3COL *, s32, s32)) njDrawLine3DSlot)((NJS_POINT3COL *) &gDbgBoxLines, 4, 2);
    gDbgBoxPoints[0] = gDbgBoxCorners[4];
    gDbgBoxPoints[1] = gDbgBoxCorners[5];
    gDbgBoxPoints[2] = gDbgBoxCorners[7];
    gDbgBoxPoints[3] = gDbgBoxCorners[6];
    gDbgBoxLines.num.count = 5;
    gDbgBoxPoints[4] = gDbgBoxCorners[4];
    (*(void (**)(NJS_POINT3COL *, s32, s32)) njDrawLine3DSlot)((NJS_POINT3COL *) &gDbgBoxLines, 4, 2);
    gDbgBoxPoints[0] = gDbgBoxCorners[0];
    gDbgBoxPoints[1] = gDbgBoxCorners[4];
    gDbgBoxPoints[2] = gDbgBoxCorners[1];
    gDbgBoxPoints[3] = gDbgBoxCorners[5];
    gDbgBoxPoints[4] = gDbgBoxCorners[2];
    gDbgBoxPoints[5] = gDbgBoxCorners[6];
    gDbgBoxPoints[6] = gDbgBoxCorners[3];
    gDbgBoxLines.num.count = 8;
    gDbgBoxPoints[7] = gDbgBoxCorners[7];
    (*(void (**)(NJS_POINT3COL *, s32, s32)) njDrawLine3DSlot)((NJS_POINT3COL *) &gDbgBoxLines, 4, 0);
}
