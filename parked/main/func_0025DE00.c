/* score 3046, 76 rows differ: 364 bytes against the disc's 320. */
#include "common.h"

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} Vec;
extern s32 D_002E7578[4];
extern Vec D_002E7588, D_002E7598;
extern Vec D_002E75E4[4];
extern Vec D_002E7614[4];
extern void func_00256D60(M *, Vec *, Vec *);
extern void func_00256C70(M *, Vec *, Vec *);

void func_0025DE00(void) {
    s32 i;

    if (D_002E7578[0] != 0) {
        func_00256D60(0, &D_002E7588, &D_002E7598);
    } else {
        D_002E7598.x = D_002E7588.x;
        D_002E7598.z = D_002E7588.z;
        D_002E7598.y = D_002E7588.y;
    }
    for (i = 0; i < 3; i++) {
        if (D_002E7578[i + 1] != 0) {
            func_00256C70(0, &D_002E75E4[i + 1], &D_002E7614[i + 1]);
        } else {
            D_002E7614[i + 1].x = D_002E75E4[i + 1].x;
            D_002E7614[i + 1].y = D_002E75E4[i + 1].y;
            D_002E7614[i + 1].z = D_002E75E4[i + 1].z;
        }
    }
}

