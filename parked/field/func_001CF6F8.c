/* Score 210: right length; which registers hold the looked-up object and its
 * model, and one loop-bound instruction. */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} Model1CF6F8;

typedef struct {
    u8 pad0[0xA];
    u8 follow;
    u8 padB[0x19];
    Model1CF6F8 *model;
} Obj1CF6F8;

typedef struct {
    f32 pos[3];
    s32 unkC;
    f32 length;
} Entry1CF6F8;

typedef struct {
    s32 head;
    u32 count;
    Entry1CF6F8 entries[1];
} Trail1CF6F8;

typedef struct {
    u8 pad0[0x44];
    Trail1CF6F8 *trail;
} Field1CF6F8;

extern Field1CF6F8 *PartyGetState(void);
extern Obj1CF6F8 *PartyMemberGet(s32 index);

void PartyTrailRefill(void) {
    s32 place = 0;
    s32 i;
    f32 *from;
    Trail1CF6F8 *trail = PartyGetState()->trail;
    trail->head = 0;
    from = PartyMemberGet(0)->model->pos;
    for (i = 1; i < 4; i++) {
        Obj1CF6F8 *o = PartyMemberGet(i);
        if (o != 0) {
            f32 *to = o->model->pos;
            f32 dx;
            f32 dz;
            f32 step;
            s32 k;
            s32 end;
            k = 5;
            o->follow = k;
            end = place + k;
            dx = to[0] - from[0];
            dz = to[1] - from[1];
            step = sqrtf((((dx / 5.0f) * (dx / 5.0f)) + ((dz / 5.0f) * (dz / 5.0f))) + ((dz / 5.0f) * (dz / 5.0f)));
            do {
            }
            while (0);
            for (k = place; k < (place + 7); k++) {
                f32 r = (k - place) / 5.0f;
                Entry1CF6F8 *e = &trail->entries[k];
                e->unkC = 0;
                e->pos[0] = from[0] + (dx * r);
                e->pos[1] = from[1] + (dz * r);
                e->pos[2] = from[2] + (dz * r);
                e->length = step;
            }
            place = end;
            from = to;
        }
    }
    trail->head = 0;
}
