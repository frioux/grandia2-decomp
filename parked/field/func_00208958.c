/* score 15 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    u8 *base;
    u32 next;
    u32 end;
} Arena;

u32 func_00208958(Arena *arena, s32 size) {
    u32 from = arena->next;
    u32 result;
    u32 new_var;
    new_var = from;
    if (new_var & 3) {
        from = (from & (~3)) + 4;
    }
    {
        u32 to = from + size;
        result = to < arena->end;
        if (result != 0) {
            arena->next = to;
            new_var = from;
            result = new_var;
        }
    }
    return result;
}
