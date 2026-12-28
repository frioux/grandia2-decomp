#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} Model1CCB18;

typedef struct {
    u8 pad0[0x24];
    Model1CCB18 *model;
} Obj1CCB18;

typedef struct {
    f32 x, y, z;
    u8 padC[8];
} Entry1CCB18;

typedef struct {
    s32 head;
    u32 count;
    Entry1CCB18 entries[1];
} Trail1CCB18;

extern struct {
    u8 pad0[0x44];
    Trail1CCB18 *trail;
} D_00239840;

extern Obj1CCB18 *func_001CEE38(s32 index);

/* put the party and the leader's trail at one place */
void func_001CCB18(f32 *pos) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];
    s32 i;
    Trail1CCB18 *trail;

    for (i = 0; i < 4; i++) {
        Obj1CCB18 *o = func_001CEE38(i);
        Model1CCB18 *m;

        if (o == 0) {
            break;
        }
        m = o->model;
        if (m == 0) {
            break;
        }
        m->pos[0] = x;
        m->pos[1] = y;
        m->pos[2] = z;
    }
    trail = D_00239840.trail;
    for (i = 0; i <= trail->count; i++) {
        Entry1CCB18 *p = &trail->entries[i];

        p->x = x;
        p->y = y;
        p->z = z;
    }
    trail->head = 0;
}
