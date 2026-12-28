#include "common.h"

typedef struct {
    f32 x0;
    f32 pad4;
    f32 z0;
    f32 x1;
    f32 pad10;
    f32 z1;
    f32 x2;
    f32 pad1C;
    f32 z2;
} S224458;

extern s32 func_00224570(f32 *, f32 *, f32 *);

s32 func_00224458(S224458 *t, f32 *p) {
    f32 a[2];
    f32 pad0[2];
    f32 b[4];
    f32 pt[2];
    f32 c[4];
    s32 i;

    for (i = 0; i < 3; i++) {
        pt[0] = p[0];
        pt[1] = p[2];
        switch (i) {
        case 0:
            c[0] = t->x0;
            c[1] = t->z0;
            a[0] = t->x1;
            break;
        }
        if (func_00224570(c, b, pt) == 0) {
            return 0;
        }
    }
    return 1;
}
