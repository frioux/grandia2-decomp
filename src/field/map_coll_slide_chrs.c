/* The map's collisions: keeping a move out of the characters standing about. */
#include "common.h"
#include "field_party.h"
#include "field_tenant.h"

#define CHR_RADIUS 40.0f

extern s32 mapPolyHitFlags;

s32 ChrTenantCountGet(void);
TenantChr *ChrTenantGetChecked(s32 i);
FieldActor *PartyMemberGet(s32 i);
s32 MapCollPushCircle(f32 *c, f32 radius, f32 *v, f32 *pos, f32 r);

/* Whether a tenant is there and active. */
static inline s32 TenantInPlay(TenantChr *o) {
    s32 flag = o->flags & TENANT_PRESENT;

    if (flag) {
        flag = o->flags & TENANT_ACTIVE;
    }
    return flag;
}

/* Keeps a circle of radius r moving by v from pos out of the map's tenants and
 * the party's leader. Returns what the last one tried gave. */
s32 MapCollSlideChrs(f32 *v, f32 *pos, f32 r) {
    s32 i;
    s32 hit = 0;
    s32 count = ChrTenantCountGet();

    for (i = 0; i < count; i++) {
        TenantChr *o = ChrTenantGetChecked(i);

        if (o == NULL) {
            continue;
        }
        while (!(o->flags & TENANT_HAS_PARTS) && TenantInPlay(o)) {
            FieldActorModel *m = o->model;
            f32 dx, dy, dz;

            dx = m->pos[0];
            dx -= pos[0];
            dy = m->pos[1];
            dy -= pos[1];
            dz = m->pos[2] - pos[2];

            if (!(__builtin_fabsf(dy) > 200.0f) && __builtin_fabsf(dx * dx + dz * dz) > 2.0f) {
                hit = MapCollPushCircle(m->pos, CHR_RADIUS, v, pos, r);
                if (hit) {
                    mapPolyHitFlags |= 4;
                }
            }
            break;
        }
    }
    for (i = 0; i < 1; i++) {
        FieldActorModel *m = PartyMemberGet(i)->model;
        f32 dx, dy, dz;

        dx = m->pos[0];
        dx -= pos[0];
        dy = m->pos[1];
        dy -= pos[1];
        dz = m->pos[2] - pos[2];

        if (__builtin_fabsf(dy) > 200.0f) {
            continue;
        }
        if (!(__builtin_fabsf(dx * dx + dz * dz) > 2.0f)) {
            return hit;
        }
        hit = MapCollPushCircle(m->pos, CHR_RADIUS, v, pos, r);
        if (hit) {
            mapPolyHitFlags |= 4;
        }
    }
    return hit;
}
