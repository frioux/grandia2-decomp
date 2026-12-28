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
