/* Ninja's texture memory: loading, releasing and looking up. */
#include "common.h"
#include "ninja.h"

#define TURN(m, i, j, s, c, k)         \
    t = m[i + k];                      \
    m[i + k] = t * c + m[j + k] * (s); \
    m[j + k] = m[j + k] * c - t * (s)
#define TURN_Y(m, i, j, s, c, k)       \
    t = m[i + k];                      \
    m[i + k] = t * c - m[j + k] * (s); \
    m[j + k] = m[j + k] * c + t * (s)
#define TURN_ROWS(m, i, j, s, c) \
    TURN(m, i, j, s, c, 0);      \
    TURN(m, i, j, s, c, 1);      \
    TURN(m, i, j, s, c, 2);      \
    TURN(m, i, j, s, c, 3)
#define TURN_ROWS_Y(m, i, j, s, c) \
    TURN_Y(m, i, j, s, c, 0);      \
    TURN_Y(m, i, j, s, c, 1);      \
    TURN_Y(m, i, j, s, c, 2);      \
    TURN_Y(m, i, j, s, c, 3)

typedef struct {
    s32 unk0[2];
    u8 *tex;
} E;

typedef struct {
    E *list;
    u32 count;
} L;

typedef struct {
    u8 unk0[0xC];
    NJS_VECTOR pos;
    s32 angle;
    u8 unk1C[0xC];
    NJS_VECTOR a;
    NJS_VECTOR b;
} O;

extern u8 *thTexListGetNum();
extern s32 thTex_Load_Conv(s32, s32, s32, s32, s32);
extern void thTexLoadImage(s32, s32);
extern char D_003FCC40[];
extern void scePrintf(char *);
extern char D_003FCC58[];
extern char D_003FCC70[];
extern char D_003FCC90[];
extern char D_003FCCA8[];
extern char D_003FCCC0[];
extern char D_003FCCD0[];
extern char D_003FCCF0[];
extern char D_003FCD08[];
extern char D_003FCD20[];
extern char D_003FCD40[];
extern char D_003FCD60[];
extern s32 thTexRelease();
extern void thTexReleaseAll(void);
extern s32 thTexMemListGet();
extern char D_003FCD80[];
extern char D_003FCD90[];
extern char D_003FCDA8[];
extern NJS_MATRIX njCameraMatrix;
extern void njUnitMatrix(f32 *);
extern void njCalcVector(f32 *, NJS_VECTOR *, NJS_VECTOR *);
extern void njUnitVector(NJS_VECTOR *);
extern f32 njSqrt(f32);

void njRotate(f32 *m, NJS_VECTOR *v, s32 angle);

void func_0025B508(void) {
}

s32 njReLoadTextureNum(s32 a, s32 b) {
    s32 tex = thTexListGetNum(a);

    thTexLoadImage(tex, thTex_Load_Conv(tex, b, 0, 0, 0));
    return 1;
}

void njReLoadTextureNumG(void) {
    scePrintf(D_003FCC40);
}

void njReLoadTexturePartNum(void) {
    scePrintf(D_003FCC58);
}

void njReLoadTexturePartNumG(void) {
    scePrintf(D_003FCC70);
}

void njReLoadVQCodebookNum(void) {
    scePrintf(D_003FCC90);
}

void njReLoadVQCodebookNumG(void) {
    scePrintf(D_003FCCA8);
}

void njReadBinary(void) {
    scePrintf(D_003FCCC0);
}

void njReadRectangleTexturePartNum(void) {
    scePrintf(D_003FCCD0);
}

void func_0025B5D8(void) {
}

void njReadTextureNum(void) {
    scePrintf(D_003FCCF0);
}

void njReadTextureNumG(void) {
    scePrintf(D_003FCD08);
}

void njReleaseCacheTextureAll(void) {
    scePrintf(D_003FCD20);
}

void njReleaseCacheTextureNum(void) {
    scePrintf(D_003FCD40);
}

void njReleaseCacheTextureNumG(void) {
    scePrintf(D_003FCD60);
}

s32 njReleaseTexture(L *l) {
    u32 i;
    for (i = 0; i < l->count; i++) {
        thTexRelease(l->list[i].tex, 0);
    }
    return 1;
}

void njReleaseTextureAll(void) {
    thTexReleaseAll();
}

s32 njReleaseTextureNum(s32 a) {
    return thTexRelease(a, 0) != 0 ? 1 : -1;
}

s32 njReleaseTextureListNum(void) {
    return (thTexRelease(thTexListGetNum(), 0) != 0) ? (1) : (-1);
}

s32 njReleaseTextureNumG(void) {
    return (thTexRelease(thTexMemListGet(), 0) != 0) ? (1) : (-1);
}

void njRenderStart(void) {
    scePrintf(D_003FCD80);
}

void njRenderTextureNum(void) {
    scePrintf(D_003FCD90);
}

void func_0025B770(void) {
}

void njResMatrix(void) {
    scePrintf(D_003FCDA8);
}

void njRollCameraInterest(O *o, s32 delta) {
    NJS_VECTOR v0, v1, v2;

    o->angle += delta;
    njUnitMatrix(njCameraMatrix);
    v0.x = o->pos.x;
    v0.y = o->pos.y;
    v0.z = o->pos.z;
    njRotate(njCameraMatrix, &v0, delta);
    v1.x = o->a.x;
    v1.y = o->a.y;
    v1.z = o->a.z;
    njCalcVector(njCameraMatrix, &v1, &o->a);
    njUnitVector(&o->a);
    v2.x = o->b.x;
    v2.y = o->b.y;
    v2.z = o->b.z;
    njCalcVector(njCameraMatrix, &v2, &o->b);
    njUnitVector(&o->b);
}

void njRotate(f32 *m, NJS_VECTOR *v, s32 angle) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 d = njSqrt((y * y) + (z * z));
    f32 t;
    f32 n;
    f32 s1;
    f32 c1;
    f32 s2;
    f32 c2;
    f32 s;
    f32 c;
    if ((z == 0.0f) && (y != 0.0f)) {
        s1 = (y > 0.0f) ? 1.0f : -1.0f;
        c1 = 0.0f;
    } else if (y == 0.0f) {
        s1 = 0.0f;
        c1 = (z > 0.0f) ? 1.0f : -1.0f;
    } else {
        s1 = y / d;
        c1 = z / d;
    }
    if ((d == 0.0f) && (x != 0.0f)) {
        s2 = (x > 0.0f) ? 1.0f : -1.0f;
        c2 = 0.0f;
    } else if (x == 0.0f) {
        s2 = 0.0f;
        c2 = (d > 0.0f) ? 1.0f : -1.0f;
    } else {
        s2 = x / 1.0f;
        c2 = d / 1.0f;
    }
    if (m == 0) {
        m = njCurrentMatrix;
    }
    n = -s1;
    TURN_ROWS(m, 4, 8, n, c1);
    TURN_ROWS_Y(m, 0, 8, s2, c2);
    s = njSin(angle);
    c = njCos(angle);
    TURN_ROWS(m, 0, 4, s, c);
    TURN_ROWS_Y(m, 0, 8, -s2, c2);
    TURN_ROWS(m, 4, 8, s1, c1);
}
