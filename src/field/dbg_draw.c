/*
 * Debug drawing: boxes, lines, spheres, cylinders and digits, and the angle
 * helpers they use.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "ninja.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S232050_arg0;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S2321D8;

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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S232BD8Vec;

typedef struct {
    S232BD8Vec *verts;
    s32 *colors;
    s32 unk8;
    s32 type;
} S232BD8;

typedef union {
    s32 i;
    f32 f;
} S232BD8Color;

typedef union { s32 i; f32 f; } S32Alias;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} DbgVec3;

typedef struct {
    DbgVec3 *verts;
    s32 *colors;
    void *tex;
    s32 count;
} DbgPoints;

typedef struct {
    s32 colors[4];
    DbgVec3 verts[4];
} DbgTriangleWork;

typedef struct {
    u8 pad0[0x4];
    s32 unk4;
} S233030_arg0;

extern u8 gPartOffsetMatrix[];
extern void ChrModelGetPartXform(s32 *, s32, s32, s32);
extern void MtxSinCos(s32, f32 *, f32 *);
extern NJS_COLOR gDbgBoxColors[8];
extern NJS_VECTOR gDbgBoxCorners[8];
extern NJS_VECTOR gDbgBoxPoints[8];
extern PointList gDbgBoxLines;
extern s32 *gFieldWorkBuffer;

s32 DbgDrawTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirDbgDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirDbgDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirDbgDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirDbgDraw(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirDbgDraw(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirDbgDraw(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointDbgDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointDbgDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWDbgDraw(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleDbgDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidDbgDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddDbgDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubDbgDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulDbgDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3DbgDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDbgDraw(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterDbgDraw(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDbgDraw(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossDbgDraw(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotDbgDraw(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisDbgDraw(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

void VecSetDbgDraw(S232050_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk0 = fparg0;
    arg0->unk4 = fparg1;
    arg0->unk8 = fparg2;
}

void ColorSetBytesDbgDraw(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    arg0[3] = arg1;
    arg0[2] = arg3;
    arg0[1] = arg2;
    arg0[0] = arg4;
}

void MemZeroDbgDraw(u8 *p, s32 size) {
    s32 n = ((u32) p) & 3;
    u32 *w;
    u32 *end;
    s32 new_var; /* matching quirk */
    s32 words;
    if (n > 0) {
        for (new_var = 0; new_var < n; new_var++) {
            p[new_var] = 0;
        }
    }
    size -= n;
    w = (u32 *) (p + n);
    words = (new_var = size >> 2);
    end = w + words;
    while (w < end) {
        *(w++) = 0;
    }
    n = size;
    n = n & 3;
    if (n > 0) {
        for (new_var = 0; new_var < n; new_var++) {
            p[new_var] = 0;
        }
    }
}

void DbgDrawMemClear(void) {
    MemZeroDbgDraw(0x8CFFF000, 0x10);
}

void ChrModelGetPartOffset(s32 *arg0, s32 arg1, s32 arg2) {
    ChrModelGetPartXform(arg0, 0, arg1, arg2);
    (*(void (**)(u8 *))njUnitMatrixSlot)(gPartOffsetMatrix);
    (*(void (**)(u8 *, s32, s32, s32))njRotateXYZSlot)(gPartOffsetMatrix, arg0[5], arg0[6], arg0[7]);
    (*(void (**)(u8 *, s32, s32))njCalcPointSlot)(gPartOffsetMatrix, arg2, arg2);
}

void VecToAngles(S2321D8 *dir, s32 *pitch, s32 *yaw) {
    f32 v[4];
    f32 x = dir->x;
    f32 y = dir->y;
    f32 z = dir->z;
    f32 length;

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

void VecToAnglesDbgDraw(S2321D8 *dir, s32 *pitch, s32 *yaw) {
    f32 v[4];
    f32 x = dir->x;
    f32 y = dir->y;
    f32 z = dir->z;
    f32 length;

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

void DbgDrawLine(S232BD8Vec *a, S232BD8Vec *b, s32 color) {
    S232BD8 prim;
    s32 *colors = gFieldWorkBuffer;
    S232BD8Vec *verts = (S232BD8Vec *)(colors + 0x10);

    prim.colors = colors;
    prim.verts = verts;
    verts[0].x = a->x;
    prim.unk8 = 0;
    verts[0].y = a->y;
    verts[0].z = a->z;
    ((S232BD8Color *) colors)[0].i = color;
    verts[1].x = b->x;
    verts[1].y = b->y;
    verts[1].z = b->z;
    ((S232BD8Color *) colors)[1].i = color;
    prim.type = 2;
    (*(void (**)(S232BD8 *, s32, s32))njDrawLine3DSlot)(&prim, 1, 0);
}

/* a circle of eight lines in the ground plane */
void DbgDrawSphere(NJS_VECTOR *center, u32 color, f32 radius) {
    NJS_POINT3COL line;
    f32 s;
    f32 c;
    s32 *work = gFieldWorkBuffer;
    NJS_COLOR *colors = (NJS_COLOR *) work;
    NJS_VECTOR *points = (NJS_VECTOR *) (work + 16);
    s32 i;
    s32 step = 0x10000 / 8;

    line.p = points;
    line.col = colors;
    line.tex = NULL;
    for (i = 0; i < 9; i++) {
        MtxSinCos(i * step, &s, &c);
        points[i].x = center->x + c * radius;
        points[i].y = center->y;
        points[i].z = center->z + s * radius;
        colors[i].color = color;
    }
    line.num = 9;
    ((void (*)(NJS_POINT3COL *, s32, u32)) *(s32 *) njDrawLine3DSlot)(&line, 8, 2);
}

void DbgDrawCylinder(S232BD8Vec *center, s32 color, f32 radius, f32 height) {
    S232BD8 prim;
    S232BD8 spare;
    S232BD8Vec *top;
    S232BD8Vec *side;
    f32 s;
    f32 c;
    S232BD8Vec *ring;
    s32 *colors;
    s32 i;
    s32 angle;

    colors = (s32 *)gFieldWorkBuffer;
    ring = (S232BD8Vec *)((u8 *)colors + 0x80);
    top = (S232BD8Vec *)((u8 *)colors + 0xF8);
    side = (S232BD8Vec *)((u8 *)colors + 0x170);
    prim.verts = ring;
    prim.colors = colors;
    prim.unk8 = 0;
    angle = 0;
    for (i = 0; i < 9; i++) {
        MtxSinCos(angle, &s, &c);
        angle += 0x2000;
        ring[i].x = center->x + c * radius;
        ring[i].y = center->y;
        ring[i].z = center->z + s * radius;
        ((S32Alias *) colors)[i * 2].i = color;
        ((S32Alias *) colors)[i * 2 + 1].i = color;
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
    prim.type = 9;
    ((void (*)(S232BD8 *, s32, s32)) *(s32 *) njDrawLine3DSlot)(&prim, 8, 2);
    prim.verts = top;
    spare.type = 9;
    ((void (*)(S232BD8 *, s32, s32)) *(s32 *) njDrawLine3DSlot)(&prim, 8, 2);
    prim.verts = side;
    spare.type = 0x10;
    ((void (*)(S232BD8 *, s32, s32)) *(s32 *) njDrawLine3DSlot)(&prim, 8, 0);
}

void DbgDrawTriangle(DbgVec3 *a, DbgVec3 *b, DbgVec3 *c, s32 color) {
    DbgPoints prim;
    DbgTriangleWork *work = gFieldWorkBuffer;

    work->colors[0] = color;
    work->colors[1] = color;
    work->colors[2] = color;
    work->colors[3] = color;
    prim.count = 4;
    prim.verts = work->verts;
    prim.colors = work->colors;
    prim.tex = NULL;
    work->verts[0].x = a->x;
    work->verts[0].y = a->y;
    work->verts[0].z = a->z;
    work->verts[1].x = b->x;
    work->verts[1].y = b->y;
    work->verts[1].z = b->z;
    work->verts[2].x = c->x;
    work->verts[2].y = c->y;
    work->verts[2].z = c->z;
    work->verts[3].x = a->x;
    work->verts[3].y = a->y;
    work->verts[3].z = a->z;
    ((void (*)(DbgPoints *, s32, s32)) *(s32 *) njDrawLine3DSlot)(&prim, 3, 2);
}

void *FileChunkGetPayload(S233030_arg0 *arg0) {
    s32 temp_new;
    temp_new = (u8 *) arg0 + 8;
    return temp_new + ((arg0->unk4) * 4);
}
