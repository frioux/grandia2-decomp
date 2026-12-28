#include "common.h"

typedef struct {
    u8 unk0[0x14];
} Entry1CF4E8;

typedef struct {
    s32 head;
    u32 count;
    Entry1CF4E8 entries[1];
} Trail1CF4E8;

/* the entry `back` places from the head of the ring */
Entry1CF4E8 *func_001CF4E8(Trail1CF4E8 *trail, s32 back) {
    u32 i = trail->head + back;

    if (i >= trail->count) {
        return &trail->entries[i - trail->count];
    }
    return &trail->entries[i];
}

/* a ring of 20-byte entries (x, y, z, flags, length) after an 8-byte head */
typedef struct {
    s32 head;
    u32 count;
} Trail1CF528;

/* the length of the trail between two places counted from its head */
f32 func_001CF528(Trail1CF528 *trail, s32 from, s32 to) {
    s32 i = from;
    s32 end;
    f32 sum;

    if (i == to) {
        return 0.0f;
    }
    i += trail->head;
    to += trail->head;
    i %= trail->count;
    end = to % trail->count;
    sum = 0.0f;
    if (end < i) {
        for (; i < trail->count; i++) {
            sum += ((f32 *)trail)[i * 5 + 6];
        }
        i = 0;
    }
    for (; i < end; i++) {
        sum += ((f32 *)trail)[i * 5 + 6];
    }
    return sum;
}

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
    /* volatile to keep the disc's order of the two loads */
    pz = *(volatile f32 *)&e->pos.z;
    px = *(volatile f32 *)&e->pos.x;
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
