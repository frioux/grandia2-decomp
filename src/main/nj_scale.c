/* Scaling of the current matrix. */
#include "common.h"

typedef struct {
    f32 m[4][4];
} M;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern char D_003FCE50[];
extern void scePrintf(char *);
extern M *njCurrentMatrix;
extern float sqrtf(float);
extern char D_003FCE60[];
extern char D_003FCE70[];
extern void thScreenPacketUpdate(void);
extern f32 njAspectX;
extern f32 njAspectY;
extern void gsSetClearColor(s32, s32, s32, s32);

void njRoundUp(void) {
    scePrintf(D_003FCE50);
}

void njScale(M *m, f32 x, f32 y, f32 z) {
    if (m == 0) {
        m = njCurrentMatrix;
    }
    m->m[0][0] *= x;
    m->m[0][1] *= x;
    m->m[0][2] *= x;
    m->m[0][3] *= x;
    m->m[1][0] *= y;
    m->m[1][1] *= y;
    m->m[1][2] *= y;
    m->m[1][3] *= y;
    m->m[2][0] *= z;
    m->m[2][1] *= z;
    m->m[2][2] *= z;
    m->m[2][3] *= z;
}

void njScaleV(f32 *v) {
    njScale(0, v[0], v[1], v[2]);
}

void njScaleEx(f32 *m, f32 *v) {
    njScale(m, v[0], v[1], v[2]);
}

f32 njScalor(f32 *v) {
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void njScalor2(void) {
    scePrintf(D_003FCE60);
}

void njSec(void) {
    scePrintf(D_003FCE70);
}

void njSetAspect(f32 x, f32 y) {
    njAspectX = x;
    njAspectY = y;
    thScreenPacketUpdate();
}

void njSetBackColor(u32 color) {
    gsSetClearColor((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF, color >> 24);
}
