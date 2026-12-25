/* five copies of an arena allocation (0x208910 to 0x208A30, mask 3 for 0x208958);
 * near: the block should be in a2. */
#include "common.h"

typedef struct {
    u8 *start;
    u32 top;
    u32 end;
} Arena;

static inline u32 Align32(u32 x) {
    u32 r = x;

    if (x & 0x1F) {
        r = (x & ~0x1F) + 0x20;
    }
    return r;
}

u32 func_00208910(Arena *arena, u32 size) {
    u32 block = Align32(arena->top);
    u32 next = block + size;
    if (next < arena->end) {
        arena->top = next;
        return block;
    }
}
