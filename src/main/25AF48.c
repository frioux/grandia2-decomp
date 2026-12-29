#include "common.h"

extern char D_003FCA20[];
extern void scePrintf(char *);
extern char D_003FCA38[];
extern char D_003FCA48[];

void njPrintPeripheralInfo(void) {
    scePrintf(D_003FCA20);
}

void njPrintSize(void) {
}

void njProject(void) {
    scePrintf(D_003FCA38);
}

void njProject2(void) {
    scePrintf(D_003FCA48);
}

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} Vec;
extern M *njCurrentMatrix;

typedef struct {
    f32 x, y;
} Pt;
typedef struct {
    f32 scale;
    f32 unk4, unk8;
    f32 cx, cy;
} S;
extern S njScreen;
extern f32 njAspectX, njAspectY;

void njProjectScreen(M *m, Vec *in, Pt *out) {
    Vec t;
    f32 w;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    t.x = m->m[0][0] * in->x + m->m[1][0] * in->y + m->m[2][0] * in->z + m->m[3][0];
    t.y = m->m[0][1] * in->x + m->m[1][1] * in->y + m->m[2][1] * in->z + m->m[3][1];
    t.z = m->m[0][2] * in->x + m->m[1][2] * in->y + m->m[2][2] * in->z + m->m[3][2];
    w = 1.0f / t.z;
    out->x = njScreen.scale * t.x * w * njAspectX + njScreen.cx;
    out->y = njScreen.scale * t.y * w * njAspectY + njScreen.cy;
}
