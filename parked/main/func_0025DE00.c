/* levers best, score 348; note the disc uses index [i + 1] for every array in the loop, this draft does not. */
#include "common.h"

typedef struct  {
    f32 m[4][4];
} M;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
extern s32 D_002E7578[4];
extern Vec D_002E7588;
extern Vec D_002E7598;
extern Vec D_002E75E4[4];
extern Vec D_002E7614[4];
extern void func_00256D60(M *, Vec *, Vec *);
extern void func_00256C70(M *, Vec *, Vec *);

void func_0025DE00(void) {
    s32 i;
    if (D_002E7578[0] != 0) {
        func_00256D60(0, &D_002E7588, &D_002E7598);
    } else {
        D_002E7598.y = D_002E7588.y;
        D_002E7598.x = D_002E7588.x;
        D_002E7598.z = D_002E7588.z;
    }
    for (i = 0; i < 3; i++) {
        if (D_002E7578[i + 0x2] != 0) {
            func_00256C70(0, &D_002E75E4[i + 0x1], &D_002E7614[i + 0x2]);
        } else {
            D_002E7614[i + 0x2].x = D_002E75E4[i + 0x2].x;
            D_002E7614[i + 0x2].y = D_002E75E4[i + 0x2].y;
            D_002E7614[i + 0x2].z = D_002E75E4[i + 0x2].z;
        }
    }
}
