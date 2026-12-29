/* Ninja's maths: trigonometry, distances and intersections. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    Vec p;
    Vec d;
} Line;

typedef struct {
    s32 a;
    f32 b;
    u32 c;
} S;

extern char D_003FC278[];
extern void scePrintf(char *);
extern char D_003FC290[];
extern s32 njControl3DFlags;
extern s32 njControl3DToggleBits;
extern f32 cosf(f32);
extern char D_003FC2A8[];
extern char D_003FC2B8[];
extern char D_003FC2C0[];
extern char D_003FC2D0[];
extern char D_003FC2E8[];
extern char D_003FC300[];
extern f32 *njCurrentMatrix;
extern char D_003FC310[];
extern char D_003FC320[];
extern f32 sqrtf(f32);
extern float sqrtf(float);
extern char D_003FC330[];
extern char D_003FC340[];
extern char D_003FC358[];
extern s32 njCurrentTextureNum;
extern s32 thTexListGetNum(s32);
extern void __th_PolygonEntry(s32, void *, S *, void *, u64);

void njColorClampMode(void) {
    scePrintf(D_003FC278);
}

void njCombination(void) {
    scePrintf(D_003FC290);
}

void njControl3D(s32 arg0) {
    if (arg0 & 0x40000000) {
        njControl3DToggleBits ^= arg0 & 0x3FF00000;
        return;
    }
    njControl3DFlags = arg0;
}

f32 njCos(s32 x) {
    return cosf(x * 6.283184 / 65536.0);
}

void njCosec(void) {
    scePrintf(D_003FC2A8);
}

void njCot(void) {
    scePrintf(D_003FC2B8);
}

void njCreateLight(void) {
    scePrintf(D_003FC2C0);
}

void njCubicBezierSpline(void) {
    scePrintf(D_003FC2D0);
}

void njDeleteAllLight(void) {
    scePrintf(D_003FC2E8);
}

void njDeleteLight(void) {
    scePrintf(D_003FC300);
}

f32 njDetMatrix(f32 *m) {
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
    scePrintf(D_003FC310);
}

void njDistanceL2PL(void) {
    scePrintf(D_003FC320);
}

f32 njDistanceP2L(Vec *p, Line *l, Vec *out) {
    f32 t;
    f32 dx, dy, dz;

    if (out != 0) {
        t = -(l->d.x * (l->p.x - p->x) + l->d.y * (l->p.y - p->y) + l->d.z * (l->p.z - p->z)) / (l->d.x * l->d.x + l->d.y * l->d.y + l->d.z * l->d.z);
        out->x = l->p.x + t * l->d.x;
        out->y = l->p.y + t * l->d.y;
        out->z = l->p.z + t * l->d.z;
        dx = out->x - p->x;
        dy = out->y - p->y;
        dz = out->z - p->z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
}

f32 njDistanceP2P(f32 *a, f32 *b) {
    f32 x = a[0] - b[0];
    f32 y = a[1] - b[1];
    f32 z = a[2] - b[2];

    return sqrtf(x * x + y * y + z * z);
}

void njDistanceP2PL(void) {
    scePrintf(D_003FC330);
}

void njDistancePL2PL(void) {
    scePrintf(D_003FC340);
}

void njDrawCircle2D(void) {
    scePrintf(D_003FC358);
}

void njDrawPrimitive2D(void *a, s32 b, void *c, s32 d, f32 f) {
    S s;
    s32 t = 0;
    if (d < 0) {
        t = thTexListGetNum(njCurrentTextureNum);
    }
    s.a = b;
    {
        u8 blend = (d & 0x40) >> 5;

        s.b = f;
        s.c = d;
        __th_PolygonEntry(t, a, &s, c, blend);
    }
}
