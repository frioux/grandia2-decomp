/* Points and vectors through the current matrix. */
#include "common.h"
#include "ninja.h"

extern s32 njTexClamp;
extern s32 njTexFilterMode;
extern s32 njTexFlip;
extern s32 njTexShadingMode;
extern void scePrintf(char *);

void njTextureClamp(s32 value) {
    njTexClamp = value;
}

void njTextureFilterMode(s32 value) {
    njTexFilterMode = value;
}

void njTextureFlip(s32 value) {
    njTexFlip = value;
}

void njTextureShadingMode(s32 value) {
    njTexShadingMode = value;
}

void njTranslate(NJS_MATRIX *matrix, f32 x, f32 y, f32 z) {
    f32 *m = (f32 *)matrix;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    m[12] = m[12] + (x * m[0] + y * m[4] + z * m[8]);
    m[13] = m[13] + (x * m[1] + y * m[5] + z * m[9]);
    m[14] = m[14] + (x * m[2] + y * m[6] + z * m[10]);
    m[15] = m[15] + (x * m[3] + y * m[7] + z * m[11]);
}

void njTranslateCameraPosition(NJS_CAMERA *camera, f32 x, f32 y, f32 z) {
    camera->pos.x += x;
    camera->pos.y += y;
    camera->pos.z += z;
}

void njTranslateV(NJS_VECTOR *v) {
    njTranslate(0, v->x, v->y, v->z);
}

void njTranslateLight(void) {
    scePrintf(STR_003FD140);
}

void njTranslateLightV(void) {
    scePrintf(STR_003FD158);
}

void njTranslateEx(NJS_MATRIX *m, NJS_VECTOR *v) {
    njTranslate(m, v->x, v->y, v->z);
}

void njTransposeMatrix(NJS_MATRIX *matrix) {
    f32 *m = (f32 *)matrix;
    f32 t01, t02, t03, t12, t13, t23;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    t01 = m[1];
    t02 = m[2];
    t03 = m[3];
    t12 = m[6];
    t13 = m[7];
    t23 = m[11];
    m[1] = m[4];
    m[2] = m[8];
    m[3] = m[12];
    m[6] = m[9];
    m[7] = m[13];
    m[11] = m[14];
    m[4] = t01;
    m[8] = t02;
    m[12] = t03;
    m[9] = t12;
    m[13] = t13;
    m[14] = t23;
}
