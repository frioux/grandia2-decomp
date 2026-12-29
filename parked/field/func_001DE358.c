/* score 940. The test of the flag that enables the push is laid out differently. */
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
extern s32 mapPolyHitFlags;

s32 ChrTenantCountGet(void);
Obj *ChrTenantGetChecked(s32);
Chr *PartyMemberGet(s32);
s32 MapCollPushCircle(f32 *, VuVec3 *, VuVec3 *, f32, f32);

s32 MapCollSlideChrs(VuVec3 *v, VuVec3 *pos, f32 r) {
    s32 n;
    s32 i;
    s32 hit;
    i = 0;
    hit = 0;
    n = ChrTenantCountGet();
    for (; i < n; i++) {
        Obj *o = ChrTenantGetChecked(i);
        Model *m;
        f32 dx;
        f32 dy;
        f32 dz;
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
                if (2.0f < __builtin_fabsf((dz * dz) + (dx * dx))) {
                    hit = MapCollPushCircle(m->pos, v, pos, 40.0f, r);
                    if (hit) {
                        mapPolyHitFlags |= 4;
                    }
                }
            }
            break;
        }
    }
    for (i = 0; i < 1; i++) {
        Model *m = PartyMemberGet(i)->model;
        f32 dx;
        f32 dy;
        f32 dz;
        dy = m->pos[1] - pos->y;
        dx = m->pos[0] - pos->x;
        dz = m->pos[2] - pos->z;
        do {
        }
        while (0);
        do {
        }
        while (0);
        if (200.0f < __builtin_fabsf(dy)) {
            continue;
        }
        if (!(2.0f < __builtin_fabsf((dx * dx) + (dz * dz)))) {
            break;
        }
        hit = MapCollPushCircle(m->pos, v, pos, 40.0f, r);
        if (hit) {
            mapPolyHitFlags |= 4;
        }
    }
    return hit;
}
