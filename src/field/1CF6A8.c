#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec1CF6A8;

typedef struct {
    Vec1CF6A8 pos;
    s32 unkC;
    f32 unk10;
} Entry1CF6A8;

typedef struct {
    s32 head;
    u32 count;
    Entry1CF6A8 entries[1];
} Trail1CF6A8;

void func_001CF6A8(Trail1CF6A8 *trail, Vec1CF6A8 *pos, s32 value) {
    Entry1CF6A8 *e = trail->entries;
    u32 i;

    for (i = 0; i < trail->count; i++) {
        e->unkC = value;
        e->pos.x = pos->x;
        e->pos.y = pos->y;
        e->pos.z = pos->z;
        e->unk10 = 0.0f;
        e++;
    }
    trail->head = 0;
}
