/* score 285 - near miss, registers or instruction order differ */
#pragma oldas
#include "common.h"

typedef struct  {
    u8 *start;
    u32 top;
    u32 end;
} Arena;
typedef struct  {
    u8 pad0[0x18];
    s32 *nodes;
    s32 *large;
    s32 *small;
    u32 unk24;
    u32 bumpTop;
    u32 bumpEnd;
    u32 wordStart;
    u32 wordTop;
    u32 wordEnd;
    Arena arena;
} Context;
extern Context *D_0023A878;

void func_00209678(void) {
    Context *context = D_0023A878;
    Context *new_var;
    u32 *word;
    u32 *end;
    context->wordTop = context->wordStart;
    context->bumpTop = new_var->unk24;
    new_var = context;
    word = (u32 *) context->wordStart;
    end = (u32 *) context->wordEnd;
    *context->nodes = 0;
    *new_var->large = 0;
    *new_var->small = 0;
    while (word < end) {
        *(word++) = 0;
        *(word++) = 0;
        *(word++) = 0;
        *(word++) = 0;
    }
    context->arena.top = (u32) context->arena.start;
}
