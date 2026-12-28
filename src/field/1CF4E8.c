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
