/* score 2170. The test of the flag that enables the push is laid out differently. */
#include "common.h"

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) VuVec3;

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;

typedef struct Obj {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    Model *model;
} Obj;

typedef struct Chr {
    u8 pad0[0x24];
    Model *model;
} Chr;

extern s32 D_00239E88;

s32 func_001D3E08(void);
Obj *func_001D5200(s32);
Chr *func_001CEE38(s32);
s32 func_001DF588(f32 *, VuVec3 *, VuVec3 *, f32, f32);

/* Pushes a moving circle off the enemies in its way, then off the leader. */
s32 func_001DE358(VuVec3 *v, VuVec3 *pos, f32 r) {
    s32 n, i, hit;

    i = 0;
    hit = 0;
    n = func_001D3E08();
    for (; i < n; i++) {
        Obj *o = func_001D5200(i);
        Model *m;
        f32 dx, dy, dz;

        if (o == 0) {
            continue;
        }
        if (o->flags & 0x10) {
            continue;
        }
        if (!(o->flags & 0x1000)) {
            continue;
        }
        while (o->flags & 2) {
            m = o->model;
            dy = m->pos[1] - pos->y;
            dx = m->pos[0] - pos->x;
            dz = m->pos[2] - pos->z;
            if (!(200.0f < __builtin_fabsf(dy))) {
                if (2.0f < __builtin_fabsf(dx * dx + dz * dz)) {
                    hit = func_001DF588(m->pos, v, pos, 40.0f, r);
                    if (hit) {
                        D_00239E88 |= 4;
                    }
                }
            }
            break;
        }
    }
    for (i = 0; i < 1; i++) {
        Model *m = func_001CEE38(i)->model;
        f32 dx, dy, dz;

        dy = m->pos[1] - pos->y;
        dx = m->pos[0] - pos->x;
        dz = m->pos[2] - pos->z;
        if (200.0f < __builtin_fabsf(dy)) {
            continue;
        }
        if (!(2.0f < __builtin_fabsf(dx * dx + dz * dz))) {
            break;
        }
        hit = func_001DF588(m->pos, v, pos, 40.0f, r);
        if (hit) {
            D_00239E88 |= 4;
        }
    }
    return hit;
}
