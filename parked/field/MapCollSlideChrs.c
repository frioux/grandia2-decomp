/* Parked: score 815. One difference of layout: on the disc the test of flag 2 (while) is once,
 * below its body, and reached by a jump; here the compiler copies it to the front and the jump goes.
 * duplicate_loop_exit_test (jump.c) leaves a test with a nested loop note, a label or a call in it,
 * but a later jump pass then moves the test up, as it does for plain gotos. A second jump to the
 * test's label keeps it below (seen with a live one); every second jump that leaves no code
 * was gone before that pass.
 * Also tried (all still move the test up, 815 unless noted): the test as a flag variable or `for`
 * with a flag step; an inline test or whole per-object body (an early `return` instead of `while`
 * gives 805, as does `if (..) goto body`, but both swap s4/s5); `||`/`&&`/`?:` conditions (labels,
 * 1100+); do {} while (0) in the condition; redundant checks of o, its flags or i in the body that
 * cse removes (the test still moves); goto forms with loops or a switch around the test; `continue`
 * under a never-true condition that only nonzero-bits could prove (stays a real loop, 600+ bytes).
 * The permuter (8 minutes, -j 2) found no zero. In the -da dumps, with a loop note in the
 * condition the test is still below the body after the first jump pass and moves in the one after
 * cse: a second reference to its label has to last through that. */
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
    s32 i = 0;
    s32 hit = 0;
    s32 n = ChrTenantCountGet();

    for (; i < n; i++) {
        Obj *o = ChrTenantGetChecked(i);
        Model *m;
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
            {
                f32 dx, dy, dz;
                dx = m->pos[0];
                dx -= pos->x;
                dy = m->pos[1];
                dy -= pos->y;
                dz = m->pos[2] - pos->z;
                if (200.0f < __builtin_fabsf(dy)) {
                    break;
                }
                if (2.0f < __builtin_fabsf(dx * dx + dz * dz)) {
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
        do {
            f32 dx, dy, dz;
            dx = m->pos[0];
            dx -= pos->x;
            dy = m->pos[1];
            dy -= pos->y;
            dz = m->pos[2] - pos->z;
            if (200.0f < __builtin_fabsf(dy)) {
                break;
            }
            if (!(2.0f < __builtin_fabsf(dx * dx + dz * dz))) {
                goto done;
            }
            hit = MapCollPushCircle(m->pos, v, pos, 40.0f, r);
            if (hit) {
                mapPolyHitFlags |= 4;
            }
        } while (0);
    }
    done:
    return hit;
}
