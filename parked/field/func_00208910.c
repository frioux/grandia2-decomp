/* five copies of an arena allocation (0x208910 to 0x208A30, mask 3 for 0x208958): the block should be in a2. */
#include "common.h"

typedef struct {
    u8 *start;
    u32 top;
    u32 end;
} Arena;

#define ALIGN(x) (((x) & 0x1F) ? ((x) & ~0x1F) + 0x20 : (x))

u32 func_00208910(Arena *arena, u32 size) {
    u32 next = arena->top;
    u32 block = next;

    if (next & 0x1F) {
        block = (next & ~0x1F) + 0x20;
    }
    next = block + size;
    {
        s32 ok = next < arena->end;

        if (ok) {
            arena->top = next;
            ok = block;
        }
        return ok;
    }
}
