#include "common.h"

typedef struct {
    u8 *start;
    u32 top;
    u32 end;
} Arena;

static inline u32 Align32(u32 x) {
    if (x & 0x1F) {
        x = (x & ~0x1F) + 0x20;
    }
    return x;
}

u32 func_00208910(Arena *arena, u32 size) {
//{
    u32 block = Align32(arena->top);
    u32 next = block + size;
//|
    u32 block;
    u32 next;

    block = Align32(arena->top);
    next = block + size;
//}
//{
    if (next < arena->end) {
        arena->top = next;
        return block;
    }
    return 0;
//|
    if (next >= arena->end) {
        return 0;
    }
    arena->top = next;
    return block;
//|
    if (next >= arena->end) {
        block = 0;
    } else {
        arena->top = next;
    }
    return block;
//}
}
