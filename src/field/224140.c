#include "common.h"

typedef struct {
    s16 v[3];
    s16 pad;
    f32 cx;
    f32 cz;
    f32 radius;
} S224140Tri;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S224140Vec;

extern s32 D_0023B19C;
extern S224140Tri *D_0024977C;
extern S224140Vec *D_00249778;

void func_00224140(void) {
    S224140Vec p[3];
    S224140Tri *tri;
    f32 cx;
    f32 cz;
    f32 dx;
    f32 dz;
    s32 i;
    s32 j;

    for (i = 0; i < D_0023B19C; i++) {
        tri = &D_0024977C[i];
        for (j = 0; j < 3; j++) {
            S224140Vec *v = &D_00249778[tri->v[j]];

            p[j].x = v->x;
            p[j].y = v->y;
            p[j].z = v->z;
        }
        cx = (p[0].x + p[1].x + p[2].x) * 0.333333f;
        cz = (p[0].z + p[1].z + p[2].z) * 0.333333f;
        dx = __builtin_fabsf(cx - p[0].x);
        dz = __builtin_fabsf(cz - p[0].z);
        if (dz < dx) {
            tri->radius = dx + dz * 0.5f;
        } else {
            tri->radius = dz + dx * 0.5f;
        }
        tri->cx = cx;
        tri->cz = cz;
    }
}

extern s32 D_0023B1E8;
extern s32 func_00224458(S224140Vec *, S224140Vec *);
extern s32 func_00224838(S224140Vec *, S224140Vec *, f32 *);

s32 func_00224278(S224140Vec *at, f32 *height) {
    S224140Vec p[3];
    f32 y;
    S224140Tri *tri;
    f32 dx;
    f32 dz;
    f32 reach;
    s32 found = 0;
    s32 i;
    s32 j;

    for (i = 0; i < D_0023B19C; i++) {
        tri = &D_0024977C[i];
        for (j = 0; j < 3; j++) {
            S224140Vec *v = &D_00249778[tri->v[j]];

            p[j].x = v->x;
            p[j].y = v->y;
            p[j].z = v->z;
        }
        if (D_0023B1E8 == 1) {
            dx = __builtin_fabsf(tri->cx - at->x);
            dz = __builtin_fabsf(tri->cz - at->z);
            if (dz < dx) {
                reach = dx + dz * 0.5f;
            } else {
                reach = dz + dx * 0.5f;
            }
            if (tri->radius < reach) {
                continue;
            }
        }
        if (func_00224458(p, at) != 0 && func_00224838(p, at, &y) != 0) {
            if (found != 0) {
                if (*height < y) {
                    *height = y;
                }
            } else {
                found = 1;
                *height = y;
            }
        }
    }
    return found;
}
