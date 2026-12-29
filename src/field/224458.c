#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S224458Vec;

typedef struct {
    f32 x;
    f32 z;
} S224458Point;

extern s32 FldRainTriSideTest(S224458Point *, S224458Point *, S224458Point *);

s32 FldRainTriContains(S224458Vec *v, S224458Vec *at) {
    S224458Point tri[3];
    S224458Point p;
    s32 i;

    for (i = 0; i < 3; i++) {
        p.x = at->x;
        p.z = at->z;
        switch (i) {
        case 0:
            tri[0].x = v[0].x;
            tri[0].z = v[0].z;
            tri[1].x = v[1].x;
            tri[1].z = v[1].z;
            tri[2].x = v[2].x;
            tri[2].z = v[2].z;
            break;
        case 1:
            tri[0].x = v[1].x;
            tri[0].z = v[1].z;
            tri[1].x = v[2].x;
            tri[1].z = v[2].z;
            tri[2].x = v[0].x;
            tri[2].z = v[0].z;
            break;
        case 2:
            tri[0].x = v[0].x;
            tri[0].z = v[0].z;
            tri[1].x = v[2].x;
            tri[1].z = v[2].z;
            tri[2].x = v[1].x;
            tri[2].z = v[1].z;
            break;
        default:
            return 0;
        }
        if (FldRainTriSideTest(&tri[0], &tri[2], &p) == 0) {
            return 0;
        }
    }
    return 1;
}
