#include "common.h"

extern char D_003FCE50[];
extern void func_002A6A80(char *);

void njRoundUp(void) {
    func_002A6A80(D_003FCE50);
}

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} Vec;
extern M *D_002E6BA0;

void func_0025C450(M *m, f32 x, f32 y, f32 z) {
    if (m == 0) {
        m = D_002E6BA0;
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
