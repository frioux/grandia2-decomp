#include "common.h"
#include "slots.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;

typedef struct Places {
    u8 pad0[0x20];
    Vec3 p[6];
} Places;

typedef struct Obj {
    u8 pad0[0xC];
    Model *model;
    u8 pad10[0x90];
    Places *places;
} Obj;

void ChrTenantAreaGetPoint(Obj *, s32, f32 *);

/* Picks the nearest of an object's six places, or the farthest. */
s32 ChrTenantFindAreaPoint(Obj *o, f32 *out, s8 far) {
    f32 v[3];
    f32 best = 0.0f;
    s32 found, i;

    if (!far) {
        best = 65535.0f;
    }
    found = -1;
    for (i = 0; i < 6; i++) {
        f32 dx, dy, dz, dist;

        v[0] = o->places->p[i].x;
        v[1] = o->places->p[i].y;
        v[2] = o->places->p[i].z;
        if (v[0] == 0.0f && v[1] == 0.0f && v[2] == 0.0f) {
            continue;
        }
        dx = __builtin_fabsf(v[0] - o->model->pos[0]);
        dy = __builtin_fabsf(v[1] - o->model->pos[1]);
        dz = __builtin_fabsf(v[2] - o->model->pos[2]);
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (!far) {
            if (dist < best) {
                best = dist;
                found = i;
            }
        } else if (best < dist) {
            best = dist;
            found = i;
        }
    }
    if (found != -1) {
        out[0] = o->places->p[found].x;
        out[1] = o->places->p[found].y;
        out[2] = o->places->p[found].z;
        return found + 1;
    }
    ChrTenantAreaGetPoint(o, 0, out);
    return 0;
}
