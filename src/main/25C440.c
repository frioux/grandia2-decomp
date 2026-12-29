#include "common.h"

extern char D_003FCE50[];
extern void scePrintf(char *);

void njRoundUp(void) {
    scePrintf(D_003FCE50);
}

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} Vec;
extern M *njCurrentMatrix;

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
