/* Ninja's maths: trigonometry, distances and intersections. */
#include "common.h"
#include "ninja.h"

/* njControl3D: with NJD_CONTROL_3D_TOGGLE the low flags are flipped, without
 * it they replace the others */
#define NJD_CONTROL_3D_TOGGLE 0x40000000
#define NJD_CONTROL_3D_TOGGLE_BITS 0x3FF00000

/* what njDrawPrimitive2D hands the renderer */
typedef struct {
    s32 count;
    f32 priority;
    u32 attr;
} Primitive2DEntry;

extern void scePrintf(char *);
extern s32 njControl3DFlags;
extern s32 njControl3DToggleBits;
extern f32 cosf(f32);
extern f32 sqrtf(f32);
extern s32 njCurrentTextureNum;
extern s32 thTexListGetNum(s32);
extern void __th_PolygonEntry(s32, void *, Primitive2DEntry *, void *, u64);

void njColorClampMode(void) {
    scePrintf(STR_003FC278);
}

void njCombination(void) {
    scePrintf(STR_003FC290);
}

void njControl3D(s32 flags) {
    if (flags & NJD_CONTROL_3D_TOGGLE) {
        njControl3DToggleBits ^= flags & NJD_CONTROL_3D_TOGGLE_BITS;
        return;
    }
    njControl3DFlags = flags;
}

f32 njCos(Angle ang) {
    return cosf(ang * 6.283184 / 65536.0);
}

void njCosec(void) {
    scePrintf(STR_003FC2A8);
}

void njCot(void) {
    scePrintf(STR_003FC2B8);
}

void njCreateLight(void) {
    scePrintf(STR_003FC2C0);
}

void njCubicBezierSpline(void) {
    scePrintf(STR_003FC2D0);
}

void njDeleteAllLight(void) {
    scePrintf(STR_003FC2E8);
}

void njDeleteLight(void) {
    scePrintf(STR_003FC300);
}

f32 njDetMatrix(NJS_MATRIX *matrix) {
    f32 *m = (f32 *)matrix;
    f32 a;
    f32 b;
    f32 c;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    a = ((((((m[5] * m[10]) * m[15]) + ((m[6] * m[11]) * m[13])) + ((m[7] * m[9]) * m[14])) - ((m[7] * m[10]) * m[13])) - ((m[6] * m[9]) * m[15])) - ((m[5] * m[11]) * m[14]);
    b = ((((((m[4] * m[10]) * m[15]) + ((m[6] * m[11]) * m[12])) + ((m[7] * m[8]) * m[14])) - ((m[7] * m[10]) * m[12])) - ((m[6] * m[8]) * m[15])) - ((m[4] * m[11]) * m[14]);
    c = ((((((m[4] * m[9]) * m[15]) + ((m[5] * m[11]) * m[12])) + ((m[7] * m[8]) * m[13])) - ((m[7] * m[9]) * m[12])) - ((m[5] * m[8]) * m[15])) - ((m[4] * m[11]) * m[13]);
    return (((m[0] * a) - (m[1] * b)) + (m[2] * c)) - (m[3] * (((((((m[4] * m[9]) * m[14]) + ((m[5] * m[10]) * m[12])) + ((m[6] * m[8]) * m[13])) - ((m[6] * m[9]) * m[12])) - ((m[5] * m[8]) * m[14])) - ((m[4] * m[10]) * m[13])));
}

void njDistanceL2L(void) {
    scePrintf(STR_003FC310);
}

void njDistanceL2PL(void) {
    scePrintf(STR_003FC320);
}

/* the distance from a point to a line, and the foot of it on the line */
f32 njDistanceP2L(NJS_POINT3 *p, NJS_LINE *line, NJS_POINT3 *foot) {
    f32 t;
    f32 dx, dy, dz;

    if (foot != 0) {
        t = -(line->vx * (line->px - p->x) + line->vy * (line->py - p->y) + line->vz * (line->pz - p->z)) / (line->vx * line->vx + line->vy * line->vy + line->vz * line->vz);
        foot->x = line->px + t * line->vx;
        foot->y = line->py + t * line->vy;
        foot->z = line->pz + t * line->vz;
        dx = foot->x - p->x;
        dy = foot->y - p->y;
        dz = foot->z - p->z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
}

f32 njDistanceP2P(NJS_POINT3 *p1, NJS_POINT3 *p2) {
    f32 x = p1->x - p2->x;
    f32 y = p1->y - p2->y;
    f32 z = p1->z - p2->z;

    return sqrtf(x * x + y * y + z * z);
}

void njDistanceP2PL(void) {
    scePrintf(STR_003FC330);
}

void njDistancePL2PL(void) {
    scePrintf(STR_003FC340);
}

void njDrawCircle2D(void) {
    scePrintf(STR_003FC358);
}

void njDrawPrimitive2D(void *points, s32 count, void *col, s32 attr, f32 priority) {
    Primitive2DEntry entry;
    s32 texture = 0;

    if (attr < 0) {
        texture = thTexListGetNum(njCurrentTextureNum);
    }
    entry.count = count;
    {
        u8 blend = (attr & 0x40) >> 5;

        entry.priority = priority;
        entry.attr = attr;
        __th_PolygonEntry(texture, points, &entry, col, blend);
    }
}
