/* Ninja's texture memory: loading, releasing and looking up. */
#include "common.h"
#include "ninja.h"

/* matching quirk: ninja.h's njTurnRows inlines schedule differently */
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

extern NJS_TEXMEMLIST *thTexListGetNum();
extern u8 *thTex_Load_Conv(NJS_TEXMEMLIST *texture, void *data, s32 offset, u8 *image, s32 flags);
extern void thTexLoadImage(NJS_TEXMEMLIST *texture, u8 *image);
extern void scePrintf(const char *format, ...);
extern s32 thTexRelease();
extern void thTexReleaseAll(void);
extern NJS_TEXMEMLIST *thTexMemListGet();
extern NJS_MATRIX njCameraMatrix;
extern void njUnitMatrix(NJS_MATRIX *m);
extern void njCalcVector(NJS_MATRIX *, NJS_VECTOR *, NJS_VECTOR *);
extern void njUnitVector(NJS_VECTOR *);
extern f32 njSqrt(f32);

void njRotate(NJS_MATRIX *matrix, NJS_VECTOR *axis, Angle ang);

void func_0025B508(void) {
}

s32 njReLoadTextureNum(s32 number, void *data) {
    NJS_TEXMEMLIST *tex = thTexListGetNum(number);

    thTexLoadImage(tex, thTex_Load_Conv(tex, data, 0, 0, 0));
    return 1;
}

void njReLoadTextureNumG(void) {
    scePrintf(STR_003FCC40);
}

void njReLoadTexturePartNum(void) {
    scePrintf(STR_003FCC58);
}

void njReLoadTexturePartNumG(void) {
    scePrintf(STR_003FCC70);
}

void njReLoadVQCodebookNum(void) {
    scePrintf(STR_003FCC90);
}

void njReLoadVQCodebookNumG(void) {
    scePrintf(STR_003FCCA8);
}

void njReadBinary(void) {
    scePrintf(STR_003FCCC0);
}

void njReadRectangleTexturePartNum(void) {
    scePrintf(STR_003FCCD0);
}

void func_0025B5D8(void) {
}

void njReadTextureNum(void) {
    scePrintf(STR_003FCCF0);
}

void njReadTextureNumG(void) {
    scePrintf(STR_003FCD08);
}

void njReleaseCacheTextureAll(void) {
    scePrintf(STR_003FCD20);
}

void njReleaseCacheTextureNum(void) {
    scePrintf(STR_003FCD40);
}

void njReleaseCacheTextureNumG(void) {
    scePrintf(STR_003FCD60);
}

s32 njReleaseTexture(NJS_TEXLIST *texlist) {
    u32 i;
    for (i = 0; i < texlist->nbTexture; i++) {
        thTexRelease(texlist->textures[i].texaddr, 0);
    }
    return 1;
}

void njReleaseTextureAll(void) {
    thTexReleaseAll();
}

s32 njReleaseTextureNum(s32 number) {
    return thTexRelease(number, 0) != 0 ? 1 : -1;
}

s32 njReleaseTextureListNum(void) {
    return (thTexRelease(thTexListGetNum(), 0) != 0) ? (1) : (-1);
}

s32 njReleaseTextureNumG(void) {
    return (thTexRelease(thTexMemListGet(), 0) != 0) ? (1) : (-1);
}

void njRenderStart(void) {
    scePrintf(STR_003FCD80);
}

void njRenderTextureNum(void) {
    scePrintf(STR_003FCD90);
}

void func_0025B770(void) {
}

void njResMatrix(void) {
    scePrintf(STR_003FCDA8);
}

/* turns the camera's axes about the direction it looks in */
void njRollCameraInterest(NJS_CAMERA *camera, Angle ang) {
    NJS_VECTOR vec, side, up;

    camera->roll += ang;
    njUnitMatrix(&njCameraMatrix);
    vec.x = camera->vec.x;
    vec.y = camera->vec.y;
    vec.z = camera->vec.z;
    njRotate(&njCameraMatrix, &vec, ang);
    side.x = camera->side.x;
    side.y = camera->side.y;
    side.z = camera->side.z;
    njCalcVector(&njCameraMatrix, &side, &camera->side);
    njUnitVector(&camera->side);
    up.x = camera->up.x;
    up.y = camera->up.y;
    up.z = camera->up.z;
    njCalcVector(&njCameraMatrix, &up, &camera->up);
    njUnitVector(&camera->up);
}

/* turns a matrix about an axis: brings the axis onto Z, turns, and back */
void njRotate(NJS_MATRIX *matrix, NJS_VECTOR *axis, Angle ang) {
    f32 *m;
    f32 x = axis->x;
    f32 y = axis->y;
    f32 z = axis->z;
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
    m = (f32 *)matrix;
    if (m == 0) {
        m = njCurrentMatrix;
    }
    n = -s1;
    TURN_ROWS(m, 4, 8, n, c1);
    TURN_ROWS_Y(m, 0, 8, s2, c2);
    s = njSin(ang);
    c = njCos(ang);
    TURN_ROWS(m, 0, 4, s, c);
    TURN_ROWS_Y(m, 0, 8, -s2, c2);
    TURN_ROWS(m, 4, 8, s1, c1);
}
