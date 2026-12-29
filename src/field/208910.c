#include "common.h"

typedef struct {
    u8 pad0[0x4];
    u32 unk4;
    u32 unk8;
} S208910_arg0;

u32 FieldArenaAlloc32(S208910_arg0 *arg0, s32 arg1) {
    u32 temp_v1;
    u32 temp_v1_2;
    u32 var_v0;
    u32 var_a2;
    temp_v1 = arg0->unk4;
    var_a2 = temp_v1;
    if (temp_v1 & 0x1F) {
        temp_v1_2 = temp_v1 & 0xFFFFFFE0;
  do { var_a2 = temp_v1_2 + 0x20; } while (0); /* matching quirk */
    }
    temp_v1 = var_a2 + arg1;
    temp_v1_2 = temp_v1;
    var_v0 = temp_v1_2 < ((u32) (arg0->unk8));
    if (var_v0 != 0) {
        arg0->unk4 = temp_v1_2;
        var_v0 = var_a2;
    }
    temp_v1 = (double) temp_v1;
    return var_v0;
}

typedef struct  {
    u8 *base;
    u32 next;
    u32 end;
} Arena;

u32 FieldArenaAlloc4(Arena *arena, s32 size) {
    u32 from = arena->next;
    u32 result;
    u32 new_var; /* matching quirk */
    new_var = from;
    if (new_var & 3) {
        from = (from & (~3)) + 4;
    }
    new_var = from + size;
    {
        u32 to = new_var;
        result = to < arena->end;
        if (result != 0) {
            arena->next = to;
            new_var = from;
            result = new_var;
        }
    }
    return result;
}
