/* score 200, 21 rows differ: same instructions in another order. */
#include "common.h"

typedef struct {
    f32 m[4][4];
} M;
extern M *D_002E6BA0;

void func_0025D7C8(M *m) {
    f32 a, b, c, d, e, f;

    if (m == 0) {
        m = D_002E6BA0;
    }
#define SWAP(x, y) { f32 t = m->m[x][y]; m->m[x][y] = m->m[y][x]; m->m[y][x] = t; }
    SWAP(0, 1)
    SWAP(0, 2)
    SWAP(0, 3)
    SWAP(1, 2)
    SWAP(1, 3)
    SWAP(2, 3)
}

