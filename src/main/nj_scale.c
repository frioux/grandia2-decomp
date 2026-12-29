/* Scaling of the current matrix. */
#include "common.h"
#include "ninja.h"

extern void scePrintf(char *);
extern float sqrtf(float);
extern void thScreenPacketUpdate(void);
extern f32 njAspectX;
extern f32 njAspectY;
extern void gsSetClearColor(s32, s32, s32, s32);

void njRoundUp(void) {
    scePrintf(STR_003FCE50);
}

void njScale(NJS_MATRIX *matrix, f32 x, f32 y, f32 z) {
    f32 *m = (f32 *)matrix;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    m[0] *= x;
    m[1] *= x;
    m[2] *= x;
    m[3] *= x;
    m[4] *= y;
    m[5] *= y;
    m[6] *= y;
    m[7] *= y;
    m[8] *= z;
    m[9] *= z;
    m[10] *= z;
    m[11] *= z;
}

void njScaleV(NJS_VECTOR *v) {
    njScale(0, v->x, v->y, v->z);
}

void njScaleEx(NJS_MATRIX *m, NJS_VECTOR *v) {
    njScale(m, v->x, v->y, v->z);
}

/* a vector's length */
f32 njScalor(NJS_VECTOR *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void njScalor2(void) {
    scePrintf(STR_003FCE60);
}

void njSec(void) {
    scePrintf(STR_003FCE70);
}

void njSetAspect(f32 x, f32 y) {
    njAspectX = x;
    njAspectY = y;
    thScreenPacketUpdate();
}

/* the second and third colours go unused */
void njSetBackColor(u32 color, u32 c1, u32 c2) {
    gsSetClearColor((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF, color >> 24);
}
