/*
 * Debug drawing: boxes, lines, spheres, cylinders and digits, and the angle
 * helpers they use.
 */

#include "common.h"
#include "field_matrix.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_model.h"
#include "ninja.h"

/* matching quirk: NJS_POINT3COL, with a count the compiler does not move past other stores; with the
 * plain type none of 64 places for the stores of the count matched DbgDrawBox */
typedef struct {
    NJS_VECTOR *p;
    NJS_COLOR *col;
    void *tex;
    union {
        s32 count;
        f32 alias;
    } num;
} PointList;

typedef struct {
    s32 unk0;
    s32 count;
    s32 data[1];
} WordList;

/* the lines go through the slot table read as a word */
#define DrawLines(list, count, mode)                                                                         \
    ((void (*)(NJS_POINT3COL *, s32, s32)) *(s32 *) njDrawLine3DSlot)(list, count, mode)

extern f32 gPartOffsetMatrix[16];
extern NJS_COLOR gDbgBoxColors[8];
extern NJS_VECTOR gDbgBoxCorners[8];
extern NJS_VECTOR gDbgBoxPoints[8];
extern PointList gDbgBoxLines;
extern void *gFieldWorkBuffer;

#define VEC_SUFFIX DbgDraw
#include "field_vec_funcs.h"

void VecSetDbgDraw(NJS_VECTOR *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void ColorSetBytesDbgDraw(NJS_COLOR *color, u8 a, u8 g, u8 r, u8 b) {
    color->argb.a = a;
    color->argb.r = r;
    color->argb.g = g;
    color->argb.b = b;
}

void MemZeroDbgDraw(u8 *p, s32 size) {
    u32 *word;
    u32 *end;
    s32 n = (u32) p & 3;
    s32 i;

    if (n > 0) {
        for (i = 0; i < n; i++) {
            p[i] = 0;
        }
    }
    size -= n;
    word = (u32 *) (p + n);
    i = size >> 2;
    end = word + i;
    while (word < end) {
        *word++ = 0;
    }
    n = size;
    n = n & 3;
    /* the bytes left at the end, but it clears the first ones again (looks unintended) */
    if (n > 0) {
        for (i = 0; i < n; i++) {
            p[i] = 0;
        }
    }
}

/* an address of the Dreamcast's memory; nothing calls it */
void DbgDrawMemClear(void) {
    MemZeroDbgDraw(0x8CFFF000, 0x10);
}

/* the offset of a model's first part at a frame of a motion, as the model is turned */
void ChrModelGetPartOffset(ChrModel *model, s32 number, f32 frame, NodePose *pose) {
    ChrModelGetPartXform(model, 0, number, frame, pose);
    (*(void (**)(f32 *)) njUnitMatrixSlot)(gPartOffsetMatrix);
    (*(void (**)(f32 *, s32, s32, s32)) njRotateXYZSlot)(gPartOffsetMatrix, model->ang[0], model->ang[1], model->ang[2]);
    (*(void (**)(f32 *, f32 *, f32 *)) njCalcPointSlot)(gPartOffsetMatrix, pose->pos, pose->pos);
}

void VecToAngles(NJS_VECTOR *dir, s32 *pitch, s32 *yaw) {
    f32 v[4];
    f32 x = dir->x;
    f32 y = dir->y;
    f32 z = dir->z;
    f32 length;

    /* the whole part of y, so only 1 and -1 pass (looks unintended; VecToAnglesXYZ takes y itself) */
    if ((f32)abs((s32)y) > 0.999999f) {
        *pitch = 0x4000;
        *yaw = 0;
        return;
    }
    v[0] = x;
    v[1] = 0.0f;
    v[2] = z;
    v[3] = 0.0f;
    length = InvSqrt(VuVecDot(v, v));
    if (z < 0.0f) {
        *yaw = (asinf(-x * length) * 65536.0) / 6.283184;
    } else if (x < 0.0f) {
        *yaw = 0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    } else {
        *yaw = -0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    }
    *pitch = (asinf(y) * 65536.0) / 6.283184;
}

void VecToAnglesDbgDraw(NJS_VECTOR *dir, s32 *pitch, s32 *yaw) {
    f32 v[4];
    f32 x = dir->x;
    f32 y = dir->y;
    f32 z = dir->z;
    f32 length;

    /* the whole part of y, so only 1 and -1 pass (looks unintended; VecToAnglesXYZ takes y itself) */
    if ((f32)abs((s32)y) > 0.999999f) {
        *pitch = 0x4000;
        *yaw = 0;
        return;
    }
    v[0] = x;
    v[1] = 0.0f;
    v[2] = z;
    v[3] = 0.0f;
    length = InvSqrt(VuVecDot(v, v));
    if (z < 0.0f) {
        *yaw = (asinf(-x * length) * 65536.0) / 6.283184;
    } else if (x < 0.0f) {
        *yaw = 0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    } else {
        *yaw = -0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    }
    *pitch = (asinf(y) * 65536.0) / 6.283184;
}

void VecToAnglesXYZ(f32 x, f32 y, f32 z, s32 *pitch, s32 *yaw) {
    f32 length;
    f32 unused[4];

    if (__builtin_fabsf(y) > 0.999999f) {
        *pitch = 0x4000;
        *yaw = 0;
        return;
    }
    length = InvSqrt(x * x + z * z);
    if (z < 0.0f) {
        *yaw = (asinf(-x * length) * 65536.0) / 6.283184;
    } else if (x < 0.0f) {
        *yaw = 0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    } else {
        *yaw = -0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    }
    *pitch = (asinf(y) * 65536.0) / 6.283184;
}

s32 AnglesToVec(f32 *out, s32 angle, s32 heading) {
    f32 sinA;
    f32 cosA;
    f32 sinB;
    f32 cosB;
    f32 len;

    if (angle >= 0x3F49) {
        out[0] = 0.0f;
        out[1] = -1.0f;
        out[2] = 0.0f;
    } else if (angle < -0x3F48) {
        out[1] = 1.0f;
        out[0] = 0.0f;
        out[2] = 0.0f;
    } else {
        MtxSinCos(angle, &sinA, &cosA);
        MtxSinCos(heading, &sinB, &cosB);
        out[0] = sinB * cosA;
        out[2] = cosB * cosA;
        len = InvSqrt(out[0] * out[0] + out[2] * out[2]);
        out[1] = -(sinA / cosA) / len;
    }
}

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

void DbgDrawLine(NJS_VECTOR *a, NJS_VECTOR *b, s32 color) {
    NJS_POINT3COL line;
    NJS_COLOR *colors = gFieldWorkBuffer;
    NJS_VECTOR *points = (NJS_VECTOR *) (colors + 16);

    line.col = colors;
    line.p = points;
    points[0].x = a->x;
    line.tex = NULL;
    points[0].y = a->y;
    points[0].z = a->z;
    colors[0].color = color;
    points[1].x = b->x;
    points[1].y = b->y;
    points[1].z = b->z;
    colors[1].color = color;
    line.num = 2;
    (*(void (**)(NJS_POINT3COL *, s32, s32)) njDrawLine3DSlot)(&line, 1, 0);
}

/* a circle of eight lines in the ground plane */
void DbgDrawSphere(NJS_VECTOR *center, u32 color, f32 radius) {
    NJS_POINT3COL line;
    f32 sine;
    f32 cosine;
    NJS_COLOR *work = gFieldWorkBuffer;
    NJS_COLOR *colors = work;
    NJS_VECTOR *points = (NJS_VECTOR *) (work + 16);
    s32 i;
    s32 step = 0x10000 / 8;

    line.p = points;
    line.col = colors;
    line.tex = NULL;
    for (i = 0; i < 9; i++) {
        MtxSinCos(i * step, &sine, &cosine);
        points[i].x = center->x + cosine * radius;
        points[i].y = center->y;
        points[i].z = center->z + sine * radius;
        colors[i].color = color;
    }
    line.num = 9;
    DrawLines(&line, 8, 2);
}

/* two such circles and the eight lines between them */
void DbgDrawCylinder(NJS_VECTOR *center, s32 color, f32 radius, f32 height) {
    NJS_POINT3COL line;
    NJS_POINT3COL spare;
    NJS_VECTOR *top;
    NJS_VECTOR *side;
    f32 sine;
    f32 cosine;
    NJS_VECTOR *ring;
    NJS_COLOR *colors;
    s32 i;
    s32 angle;

    colors = gFieldWorkBuffer;
    ring = (NJS_VECTOR *) (colors + 32);
    top = (NJS_VECTOR *) ((u8 *) colors + 0xF8);
    side = (NJS_VECTOR *) ((u8 *) colors + 0x170);
    line.p = ring;
    line.col = colors;
    line.tex = NULL;
    angle = 0;
    for (i = 0; i < 9; i++) {
        MtxSinCos(angle, &sine, &cosine);
        angle += 0x10000 / 8;
        ring[i].x = center->x + cosine * radius;
        ring[i].y = center->y;
        ring[i].z = center->z + sine * radius;
        colors[i * 2].color = color;
        colors[i * 2 + 1].color = color;
        top[i].x = ring[i].x;
        top[i].y = ring[i].y + height;
        top[i].z = ring[i].z;
        side[i * 2].x = ring[i].x;
        side[i * 2 + 1].x = top[i].x;
        side[i * 2].y = ring[i].y;
        side[i * 2 + 1].y = top[i].y;
        side[i * 2].z = ring[i].z;
        side[i * 2 + 1].z = top[i].z;
    }
    line.num = 9;
    DrawLines(&line, 8, 2);
    line.p = top;
    /* the counts of the next two go to a list that is never drawn (looks unintended) */
    spare.num = 9;
    DrawLines(&line, 8, 2);
    line.p = side;
    spare.num = 16;
    DrawLines(&line, 8, 0);
}

typedef struct {
    s32 colors[4];
    NJS_VECTOR points[4];
} TriangleLines;

void DbgDrawTriangle(NJS_VECTOR *a, NJS_VECTOR *b, NJS_VECTOR *c, s32 color) {
    NJS_POINT3COL line;
    TriangleLines *work = gFieldWorkBuffer;

    work->colors[0] = color;
    work->colors[1] = color;
    work->colors[2] = color;
    work->colors[3] = color;
    line.num = 4;
    line.p = work->points;
    line.col = (NJS_COLOR *) work->colors;
    line.tex = NULL;
    work->points[0].x = a->x;
    work->points[0].y = a->y;
    work->points[0].z = a->z;
    work->points[1].x = b->x;
    work->points[1].y = b->y;
    work->points[1].z = b->z;
    work->points[2].x = c->x;
    work->points[2].y = c->y;
    work->points[2].z = c->z;
    work->points[3].x = a->x;
    work->points[3].y = a->y;
    work->points[3].z = a->z;
    DrawLines(&line, 3, 2);
}

/* the end of a list; nothing calls it */
s32 *FileChunkGetPayload(WordList *list) {
    s32 *data = list->data;

    return data + list->count;
}
