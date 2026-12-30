/* Map collision: slides a move along the 40-unit circles of the checked tenants and the first party member.
 *
 * Parked at score 1195 (524 bytes, disc 548). Starting point: the m2c draft/source
 * shape scores 1230; wrapping the first loop's `if (o != 0)` block in a
 * `do { ... } while (0)` (the lever for delay slots from the wrong side) makes
 * the two flags-test branches plain bne/beq instead of branch-likely, 1195.
 * `#pragma nosched` is worse (1645), `#pragma cc 991111` is unchanged, and the
 * levers tool's 980 comes from an `inline_temp` double call to
 * ChrTenantCountGet (not real: the disc calls it once).
 *
 * What still differs:
 * - i and hit have swapped saved registers (disc i=s2, hit=s1; ours i=s1,
 *   hit=s2) throughout both loops. Moving the initialisations, declaration
 *   order and do-while wraps around the loops did not change it.
 * - The second loop holds the model pointer in v0; the disc uses a0 for it.
 * - Prologue/saved-register order and the two constant loads (200.0f, 2.0f)
 *   and the lui of mapPolyHitFlags around them.
 * - The first loop's `flags & 2` test: the disc lays out the body BEFORE the
 *   test: `b .L47C; ... body ...; .L47C: bnel v0,zero,body; lw v0,0xC(a0)`,
 *   while ours puts the test first (`beql v0,zero,skip; addiu i,1; lw v0,...`).
 *   That disc layout is expand_end_loop's loop rotation (`goto test; body;
 *   test: if (cond) goto body; end:`, stmt.c) of a top-test loop. Tried every
 *   if/continue/break/do-while/goto shape of the flags tests and body
 *   conditions (54-variant grid), and while(o->flags & 2) loops with and
 *   without a trailing break and with a local flags: when every path breaks the
 *   compiler simplifies the loop back to an if; without the break the loop
 *   reloads flags and duplicates the exit test. Not found yet. */
#include "common.h"
#include "field_model.h"
#include "field_party.h"
#include "field_tenant.h"
#include "field_mappoly.h"

extern s32 mapPolyHitFlags;
s32 ChrTenantCountGet(void);
TenantChr *ChrTenantGetChecked(s32 i);
s32 MapCollPushCircle(f32 *c, f32 radius, void *v, MapPolyVec *pos, f32 r);

s32 MapCollSlideChrs(void *v, MapPolyVec *pos, f32 r) {
    TenantChr *o;
    ChrModel *model;
    s32 count;
    s32 i;
    s32 hit;
    f32 dx, dy, dz;

    hit = 0;
    count = ChrTenantCountGet();
    if (count > 0) {
        for (i = 0; i < count; i++) {
            o = ChrTenantGetChecked(i);
            do {
                if (o != 0) {
                    if (!(o->flags & 0x10)) {
                        if (o->flags & 0x1000) {
                            if (o->flags & 2) {
                                model = o->model;
                                dx = model->pos[0] - pos->x;
                                dy = model->pos[1] - pos->y;
                                dz = model->pos[2] - pos->z;
                                if (!(fabsf(dy) > 200.0f) && (fabsf(dx * dx + dz * dz) > 2.0f)) {
                                    hit = MapCollPushCircle(model->pos, 40.0f, v, pos, r);
                                    if (hit != 0) {
                                        mapPolyHitFlags |= 4;
                                    }
                                }
                            }
                        }
                    }
                }
            } while (0);
        }
    }
    i = 0;
    do {
        model = PartyMemberGet(i)->model;
        dx = model->pos[0] - pos->x;
        dy = model->pos[1] - pos->y;
        dz = model->pos[2] - pos->z;
        if (fabsf(dy) > 200.0f) {
            continue;
        }
        if (!(fabsf(dx * dx + dz * dz) > 2.0f)) {
            break;
        }
        hit = MapCollPushCircle(model->pos, 40.0f, v, pos, r);
        if (hit != 0) {
            mapPolyHitFlags |= 4;
        }
    } while (++i <= 0);
    return hit;
}
