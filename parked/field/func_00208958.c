// score 270: disc loads next into the aligned register in a delay slot; a beq where ours is beql
#include "common.h"

typedef struct {
    u8 *base;
    u32 next;
    u32 end;
} Arena;

u32 func_00208958(Arena *arena, s32 size) {
    u32 from = arena->next;
    u32 result;

    if (from & 3) {
        from = (from & ~3) + 4;
    }
    {
        u32 to = from + size;

        result = to < arena->end;
        if (result != 0) {
            arena->next = to;
            result = from;
        }
    }
    return result;
}
