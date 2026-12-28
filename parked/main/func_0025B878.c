/* score 3745: the length is kept in a second register, and the registers of the loads differ. */
#include "ninja.h"

extern f32 func_0025D588(f32);

/* the sine and cosine of the angle of the point (b, a) at distance r */
#define NJ_SINCOS_OF(a, b, r, s, c)                     \
    if ((b) == 0.0f && (a) != 0.0f) {                   \
        s = (a) > 0.0f ? 1.0f : -1.0f;                  \
        c = 0.0f;                                       \
    } else if ((a) == 0.0f) {                           \
        s = 0.0f;                                       \
        c = (b) > 0.0f ? 1.0f : -1.0f;                  \
    } else {                                            \
        s = (a) / (r);                                  \
        c = (b) / (r);                                  \
    }

/* Turn the matrix by angle about the axis v (a unit vector). */
void func_0025B878(f32 *m, NJS_VECTOR *v, s32 angle) {
    f32 x = v->x, y = v->y, z = v->z;
    f32 d = func_0025D588(y * y + z * z);
    f32 s1, c1, s2, c2;
    f32 s, c;

    NJ_SINCOS_OF(y, z, d, s1, c1);
    NJ_SINCOS_OF(x, d, 1.0f, s2, c2);
    if (m == 0) {
        m = D_002E6BA0;
    }
    njTurnRows(m, 4, 8, -s1, c1);
    njTurnRows(m, 8, 0, s2, c2);
    s = func_0025D528(angle);
    c = func_00257DD0(angle);
    njTurnRows(m, 0, 4, s, c);
    njTurnRowsWhole(m, 8, 0, -s2, c2);
    njTurnRows(m, 4, 8, s1, c1);
}
