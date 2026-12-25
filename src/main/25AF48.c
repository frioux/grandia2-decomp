#include "common.h"

extern char D_003FCA20[];
extern void func_002A6A80(char *);
extern char D_003FCA38[];
extern char D_003FCA48[];

void njPrintPeripheralInfo(void) {
    func_002A6A80(D_003FCA20);
}

void func_0025AF58(void) {
}

void njProject(void) {
    func_002A6A80(D_003FCA38);
}

void njProject2(void) {
    func_002A6A80(D_003FCA48);
}

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} Vec;
extern M *D_002E6BA0;

typedef struct {
    f32 x, y;
} Pt;
typedef struct {
    f32 scale;
    f32 unk4, unk8;
    f32 cx, cy;
} S;
extern S D_002E6B08;
extern f32 D_002E6BC0, D_002E6BC4;

void func_0025AF80(M *m, Vec *in, Pt *out) {
    Vec t;
    f32 w;

    if (m == 0) {
        m = D_002E6BA0;
    }
    t.x = m->m[0][0] * in->x + m->m[1][0] * in->y + m->m[2][0] * in->z + m->m[3][0];
    t.y = m->m[0][1] * in->x + m->m[1][1] * in->y + m->m[2][1] * in->z + m->m[3][1];
    t.z = m->m[0][2] * in->x + m->m[1][2] * in->y + m->m[2][2] * in->z + m->m[3][2];
    w = 1.0f / t.z;
    out->x = D_002E6B08.scale * t.x * w * D_002E6BC0 + D_002E6B08.cx;
    out->y = D_002E6B08.scale * t.y * w * D_002E6BC4 + D_002E6B08.cy;
}
