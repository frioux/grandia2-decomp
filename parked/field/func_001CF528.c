/* Score 1650: 3 instructions shorter than the disc. */
#include "common.h"

typedef struct {
    f32 x, y, z;
    s32 unkC;
    f32 length;
} Entry1CF528;

typedef struct {
    s32 head;
    u32 count;
    Entry1CF528 entries[1];
} Trail1CF528;

/* the length of the trail between two places counted from its head */
f32 func_001CF528(Trail1CF528 *trail, s32 from, s32 to) {
    s32 i = from;
    s32 end;
    f32 sum;

    if (i == to) {
        return 0.0f;
    }
    i = (i + trail->head) % trail->count;
    end = (to + trail->head) % trail->count;
    sum = 0.0f;
    if (end < i) {
        for (; i < trail->count; i++) {
            sum += trail->entries[i].length;
        }
        i = 0;
    }
    for (; i < end; i++) {
        sum += trail->entries[i].length;
    }
    return sum;
}
