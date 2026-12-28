/* Score 20: right length; registers, operands or order differ. */
#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec1CF5F0;

typedef struct {
    Vec1CF5F0 pos;
    s32 unkC;
    f32 length;
} Entry1CF5F0;

typedef struct {
    s32 head;
    u32 count;
    Entry1CF5F0 entries[1];
} Trail1CF5F0;

void func_001CF5F0(Trail1CF5F0 *trail, Vec1CF5F0 *pos, s32 value) {
    s32 next = trail->head;
    s32 head = next;
    Entry1CF5F0 *e;
    f32 px;
    f32 pz;

    next--;
    if (next < 0) {
        next = trail->count - 1;
    }
    e = &trail->entries[head];
    px = e->pos.x;
    pz = e->pos.z;
    e = &trail->entries[next];
    e->pos.x = pos->x;
    e->unkC = value;
    do {
        e->pos.y = pos->y;
        e->pos.z = pos->z;
        e->length = (*(f32 (**)(f32))0x101994)((px - pos->x) * (px - pos->x) + (pz - pos->z) * (pz - pos->z));
        trail->head = next;
    } while (0);
}
